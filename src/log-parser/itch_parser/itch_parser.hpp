#pragma once
#include <cstdint>
#include <iostream>
#include <cstring>
#include <endian.h>
#include <string_view>

void parser_add_order(const uint8_t* data);
void parser_cancle_order(const uint8_t* data);