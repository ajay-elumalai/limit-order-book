#include <iostream>
#include <cstdint>
#include <endian.h>
#include <cstring>
#include <string_view>

// For 1 byte
uint8_t read_u8(const uint8_t* p) {
    return p[0];
}

// For 2 byte
uint16_t read_u16(const uint8_t* p) {
    uint16_t val;
    std::memcpy(&val, p, sizeof(val));
    return be16toh(val);
}

// For 4 byte
uint32_t read_u32(const uint8_t* p) {
    uint32_t val;
    std::memcpy(&val, p, sizeof(val));
    return be32toh(val);
}

// For 6 byte
uint64_t read_u48(const uint8_t* p) {
    uint64_t val = 0;
    std::memcpy(reinterpret_cast<uint8_t*>(&val) + 2, p, 6);
    return be64toh(val);
}

// For 8 byte
uint64_t read_u64(const uint8_t* p) {
    uint64_t val;
    std::memcpy(&val, p, sizeof(val));
    return be64toh(val);
}

// For order ADD
void parser_add_order(const uint8_t* data) {
    std::cout << "Order Type           : " << static_cast<char>(read_u8(data)) << "\n";
    std::cout << "Location             : " << read_u16(data + 1) << "\n";
    std::cout << "Tracking Number      : " << read_u16(data + 3) << "\n";
    std::cout << "Timestamp            : " << read_u48(data + 5) << "\n";
    std::cout << "Order Number         : " << read_u64(data + 11) << "\n";
    std::cout << "Side                 : " << static_cast<char>(read_u8(data + 19)) << "\n";
    std::cout << "Share                : " << read_u32(data + 20) << "\n";
    std::cout << "Symbol               : " << std::string_view(reinterpret_cast<const char*>(data + 24), 8) << "\n";
    std::cout << "Price                : " << read_u32(data + 32) << "\n";
}

// For order CANCLE
void parser_cancle_order(const uint8_t* data) {
    std::cout << "Order Type           : " << static_cast<char>(read_u8(data)) << "\n";
    std::cout << "Location             : " << read_u16(data + 1) << "\n";
    std::cout << "Tracking Number      : " << read_u16(data + 3) << "\n";
    std::cout << "Timestamp            : " << read_u48(data + 5) << "\n";
    std::cout << "Order Number         : " << read_u64(data + 11) << "\n";
    std::cout << "Shares               : " << read_u32(data + 19) << "\n";
}