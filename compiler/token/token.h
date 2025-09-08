#include <map>
#include <string>

namespace Slang {
    // kind of token
    enum TokenKind;

    // lookup table to provide readable names for the token kinds.
    std::map<TokenKind, std::string> tk_to_str_table;
}