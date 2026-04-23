enum class Color : int
{
    Def = 0,
    Red = 31,
    Green = 32,
    Yellow = 33,
    Blue = 34,
    Magenta = 35,
    Cyan = 36,
    White = 37
};

void Print(std::string s, Color color = Color::Def, bool endLine = true);

std::string Input(std::string inp = "", Color color = Color::Def);