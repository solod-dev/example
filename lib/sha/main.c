// The sha256 and sha512 packages
// implement the SHA hashing algorithms.

#include "so/fmt/fmt.h"
#include "so/hex/hex.h"
#include "so/sha256/sha256.h"
#include "so/sha512/sha512.h"

// print_hex outputs a hex-encoded SHA-256 or SHA-512 checksum.
static void print_hex(so_bytes sum) {
    so_byte abuf[sha512_size * 2];
    so_bytes buf = so_make_slice(so_bytes, abuf);
    so_int n = hex_encode(buf, sum);
    so_bytes hex = so_slice(buf, 0, n);
    fmt_println(fmt_str(so_bytes_string(hex)));
}

int main(void) {
    {
        // Calculate the checksum of the incoming data.
        // Create a new digest.
        sha256_digest d = sha256_new();

        // Write some bytes.
        so_bytes part1 = so_string_bytes(so_str("hello"));
        sha256_digest_write(&d, part1);
        so_bytes part2 = so_string_bytes(so_str("world"));
        sha256_digest_write(&d, part2);

        // Compute the sum.
        so_byte buf[sha256_size];
        so_bytes sum = sha256_digest_sum(&d, so_make_slice(so_bytes, buf));
        print_hex(sum);
    }
    {
        // Alternatively, calculate the checksum
        // of the input data in one shot.
        so_bytes data = so_string_bytes(so_str("hello world"));
        so_byte buf[sha512_size];
        so_bytes sum = sha512_sum512(so_make_slice(so_bytes, buf), data);
        print_hex(sum);
    }
}
