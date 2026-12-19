#pragma once

#include "common/types.h"  // Баланс и суммы на экране.

#include <string>  // Текст кнопок, подписей и счётчиков.

namespace cabinet {

inline constexpr int width = 49;
inline constexpr int waveLength = 12;
inline constexpr const char* cyan = "\033[38;2;91;223;255m";
inline constexpr const char* white = "\033[38;2;255;246;221m";
inline constexpr const char* gold = "\033[38;2;255;201;72m";
inline constexpr const char* red = "\033[38;2;255;102;98m";
inline constexpr const char* mint = "\033[38;2;94;249;177m";
inline constexpr const char* violet = "\033[38;2;222;142;255m";
inline constexpr const char* muted = "\033[38;2;146;165;200m";
inline constexpr const char* glass = "\033[48;2;7;13;27m";
inline constexpr const char* panel = "\033[48;2;32;51;84m";

void start(int columns, int rows);
void clear(Chips balance);
void showBalance(Chips balance);
void moveTo(int row, int column);
void put(int row, int column, const char* color, const std::string& text);
int cells(const std::string& text);
void center(int row, const char* color, const std::string& text);
void button(int x, const std::string& key, const std::string& label, int row = 15);
void choices(const std::string& first, const std::string& second);
void menuButton(int row);
std::string signedChips(Chips chips);

void waitFrame(int ms);
const char* light(int frame, int offset, const char* normal);
void cabinetLights(int frame, bool first = false);

}  // namespace cabinet
