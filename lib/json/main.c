// Solod provides a token-level JSON API: you read and write one JSON token
// at a time, while json_encoder and json_decoder take care of the syntax -
// adding commas and colons, checking UTF-8, and rejecting bad input.

#include "so/bytes/bytes.h"
#include "so/fmt/fmt.h"
#include "so/json/json.h"
#include "so/mem/mem.h"
#include "so/strings/strings.h"

typedef struct {
    so_string currency;
    int64_t amount;
} money;

// money_encode writes m as a JSON object.
static void money_encode(const money* m, json_encoder* enc) {
    json_encoder_begin_object(enc);
    json_encoder_cstr(enc, "currency");
    json_encoder_str(enc, m->currency);
    json_encoder_cstr(enc, "amount");
    json_encoder_int(enc, m->amount);
    json_encoder_end_object(enc);
}

// money_decode decodes m from dec, allocating the fields m owns (currency).
// It starts on the opening { and stops on the matching }.
// Release the fields with money_free and the same allocator.
static so_error* money_decode(money* m, mem_allocator* a, json_decoder* dec) {
    if (json_decoder_kind(dec) != json_kind_obj_beg) {
        // Not an object: consume the whole value so the caller
        // stays in sync, then report that nothing was decoded.
        json_decoder_skip(dec);
        return &json_err_kind;
    }
    // Decoding pulls one validated token at a time with json_decoder_next.
    // You can check each token with json_decoder_kind and read its value
    // using typed getters like json_decoder_str, json_decoder_int, or json_decoder_bool.
    while (json_decoder_next(dec) && json_decoder_kind(dec) == json_kind_string) {
        so_string key = json_decoder_str(dec);
        if (so_string_eq(key, so_str("currency"))) {
            json_decoder_next(dec);
            // json_decoder_str is a view into the decoder's buffer, valid only
            // until the next token, so an owned field must copy it.
            mem_delete_string(a, m->currency);
            m->currency = strings_clone(a, json_decoder_str(dec));
        } else if (so_string_eq(key, so_str("amount"))) {
            json_decoder_next(dec);
            m->amount = json_decoder_int(dec);
        } else {
            json_decoder_next(dec);
            json_decoder_skip(dec);
        }
    }
    return json_decoder_err(dec);
}

// money_free releases the memory p owns. It does not free p itself.
static void money_free(money* m, mem_allocator* a) {
    mem_delete_string(a, m->currency);
    *m = (money){0};
}

typedef struct {
    so_string name;
    money balance;
} person;

// person_encode writes p as a JSON object.
static void person_encode(const person* p, json_encoder* enc) {
    // Encoding is done through a series of calls
    // that match the structure of your document.
    json_encoder_begin_object(enc);
    json_encoder_cstr(enc, "name");
    json_encoder_str(enc, p->name);
    json_encoder_cstr(enc, "balance");
    // A nested value encodes itself into the same encoder.
    money_encode(&p->balance, enc);
    json_encoder_end_object(enc);
}

// person_decode decodes p from dec, allocating the fields p owns.
static so_error* person_decode(person* p, mem_allocator* a, json_decoder* dec) {
    if (json_decoder_kind(dec) != json_kind_obj_beg) {
        json_decoder_skip(dec);
        return &json_err_kind;
    }
    so_error* err = NULL;
    while (json_decoder_next(dec) && json_decoder_kind(dec) == json_kind_string) {
        so_string key = json_decoder_str(dec);
        if (so_string_eq(key, so_str("name"))) {
            json_decoder_next(dec);
            mem_delete_string(a, p->name);
            p->name = strings_clone(a, json_decoder_str(dec));
        } else if (so_string_eq(key, so_str("balance"))) {
            json_decoder_next(dec);
            // The nested value decodes itself, from the same allocator.
            so_error* e = money_decode(&p->balance, a, dec);
            if (err == NULL) err = e;
        } else {
            json_decoder_next(dec);
            json_decoder_skip(dec);
        }
    }
    return json_decoder_err(dec) != NULL ? json_decoder_err(dec) : err;
}

// person_free releases the memory p owns.
static void person_free(person* p, mem_allocator* a) {
    mem_delete_string(a, p->name);
    money_free(&p->balance, a);
    // Zeroing makes free safe to call more than once.
    *p = (person){0};
}

static void encode(void) {
    so_byte abuf[256];
    bytes_buffer out = bytes_fixed_buffer((so_bytes){abuf, 0, so_countof(abuf)});
    json_encoder enc = json_new_encoder(bytes_buffer_as_writer(&out));

    person p = {
        .name = so_str("Alice"),
        .balance = {.currency = so_str("USD"), .amount = 100},
    };
    person_encode(&p, &enc);
    json_encoder_flush(&enc);

    so_error* err = json_encoder_err(&enc);
    if (err != NULL) so_panic(err->msg);
    fmt_println(fmt_str(bytes_buffer_string(&out)));
    // {"name":"Alice","balance":{"currency":"USD","amount":100}}
}

static void decode(void) {
    so_string src = so_str("{\"name\":\"Alice\",\"balance\":{\"currency\":\"USD\",\"amount\":100}}");
    json_decoder dec = json_bytes_decoder(&mem_system, so_string_bytes(src));

    person p = {0};
    json_decoder_next(&dec);  // the opening {
    so_error* err = person_decode(&p, &mem_system, &dec);
    if (err != NULL) {
        fmt_println(fmt_cstr("decode failed:"), fmt_err(err));
    } else {
        fmt_println(fmt_str(p.name), fmt_str(p.balance.currency), fmt_int(p.balance.amount));
        // Alice USD 100
    }

    // A failed decode may still have allocated
    // some fields, so we need to free p.
    person_free(&p, &mem_system);
    json_decoder_free(&dec);
}

int main(void) {
    encode();
    decode();
}
