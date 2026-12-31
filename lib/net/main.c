// The net package provides the tools to build TCP socket servers.
//
// After you run this server, you can connect to it using nc or telnet:
//
//	nc localhost 8090
//
// Type a line of text and press Enter. The server will respond with
// the same text in uppercase, prefixed with "ACK:".

#include "so/bufio/bufio.h"
#include "so/fmt/fmt.h"
#include "so/mem/mem.h"
#include "so/net/net.h"
#include "so/strings/strings.h"
#include "so/sync/sync.h"

// handle_connection handles a single client connection, reading one line
// of text from the client and returning an uppercased response.
static void handle_connection(void* arg) {
    net_tcp_conn* conn = (net_tcp_conn*)arg;

    // Use a buffered reader with a stack buffer to read one line
    // from the client (terminated by a newline).
    so_byte rbuf[1024];
    bufio_reader reader = bufio_fixed_reader(so_make_slice(so_bytes, rbuf), net_tcp_conn_as_reader(conn));
    so_string message = {0};
    so_error* err = bufio_reader_read_string(&reader, &mem_system, '\n', &message);
    if (err != NULL) {
        fmt_printf("Read error: %v\n", fmt_err(err));
        mem_delete_string(&mem_system, message);
        net_tcp_conn_close(conn);
        mem_delete(&mem_system, conn);
        return;
    }

    // Create and send a response back to the client.
    so_string ack_msg = strings_to_upper(&mem_system, strings_trim_space(message));
    mem_delete_string(&mem_system, message);

    so_byte wbuf[1024];
    so_string response = fmt_sprintf(so_make_slice(so_bytes, wbuf), "ACK: %s\n", fmt_str(ack_msg));
    mem_delete_string(&mem_system, ack_msg);

    err = net_tcp_conn_write(conn, so_string_bytes(response), NULL);
    if (err != NULL) {
        fmt_printf("Write error: %v\n", fmt_err(err));
    }

    // Closing the connection releases resources when finished with the client.
    net_tcp_conn_close(conn);
    mem_delete(&mem_system, conn);
}

int main(void) {
    // Resolve the local address to listen on (port 8090 on all interfaces).
    netip_addr_port laddr = {0};
    so_error* err = net_resolve_addr_port(so_str(":8090"), &laddr);
    if (err != NULL) so_panic(err->msg);

    // Start listening on the given address.
    net_tcp_listener ln = {0};
    err = net_listen_tcp(laddr, &ln);
    if (err != NULL) so_panic(err->msg);

    so_byte abuf[netip_max_addr_port_len];
    so_bytes buf = so_make_slice(so_bytes, abuf);
    so_string addr_port = netip_addr_port_string(net_tcp_listener_addr(&ln), buf);
    fmt_printf("Server listening on %s\n", fmt_str(addr_port));

    // Loop indefinitely to accept new client connections.
    for (;;) {
        // Allocate the connection on the heap before accepting so it can be
        // passed to a new thread (an open net_tcp_conn must not be copied).
        net_tcp_conn* conn = mem_new(&mem_system, net_tcp_conn);
        err = net_tcp_listener_accept(&ln, conn);
        if (err != NULL) {
            fmt_printf("Error accepting conn: %v\n", fmt_err(err));
            mem_delete(&mem_system, conn);
            continue;
        }

        netip_addr_port raddr = net_tcp_conn_remote_addr(conn);
        fmt_printf("Accepted connection from %s\n", fmt_str(netip_addr_port_string(raddr, buf)));

        // Launch a new thread to handle the connection so the main loop
        // can continue accepting more connections. In real-world applications,
        // prefer a worker pool instead of spawning a thread per connection.
        sync_thread th = sync_thread_start(handle_connection, conn);
        sync_thread_detach(th);
    }
}
