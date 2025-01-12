//
// Created by y00841964 on 12/30/2024.
//
#ifndef SCANNER_H
#define SCANNER_H
#include "public/public.h"
#include <compare>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>
#include <iostream>
#include "global_enums.h"
#include "global_consts.h"


namespace scanner {

bool lookupInUnicodeMap(int code, const int* map, int mapSize);
bool isUnicodeIdentifierStart(int code, GlobalEnums::ScriptTarget languageVersion);
bool isIdentifierStart(uint32_t ch,GlobalEnums::ScriptTarget languageVersion);
bool isIdentifierPart(uint32_t ch, GlobalEnums::ScriptTarget languageVersion, GlobalEnums::LanguageVariant identifierVariant);
bool isUnicodeIdentifierPart(int code, GlobalEnums::ScriptTarget languageVersion);
bool isIdentifierText(const std::string name, GlobalEnums::ScriptTarget languageVersion, GlobalEnums::LanguageVariant identifierVariant);
std::vector<GlobalEnums::CommentRange> reduceEachLeadingCommentRange(const std::string &text, int pos, std::vector<GlobalEnums::CommentRange> comments, bool state, bool initial)
std::vector<CommentRange> getLeadingCommentRanges(const std::string& text, int pos);
bool isWhiteSpaceSingleLine(char ch);
bool isWhiteSpaceLike(char ch);
}
#endif //SCANNER_H
