export module position;

export struct Position {
    int line, col;
};

export struct Range {
    Position start, end;
};
