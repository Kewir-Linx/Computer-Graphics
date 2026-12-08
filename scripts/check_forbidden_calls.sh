#!/bin/sh
# Assignment rule: the library may only set a pixel / show / save.
# No built-in line, circle, fill or text calls anywhere in our code.
cd "$(dirname "$0")/.." || exit 1
BAD='\b(line|lineto|circle|ellipse|arc|rectangle|bar|bar3d|fillpoly|drawpoly|floodfill|setfillstyle|outtext|outtextxy|fillellipse|pieslice|sector|putimage)[[:space:]]*\('
HITS=$(grep -rniE "$BAD" --include=*.c --include=*.h common/src common/include task*/src task*/include 2>/dev/null \
    | grep -v '^[^:]*:[0-9]*:[[:space:]]*//' \
    | grep -vE '(draw_|fill_|set_|init_|save_|clear_)[A-Za-z_]*\(' \
    | grep -vE '^[^:]*:[0-9]*:[[:space:]]*(void|int|bool|float|double|static|Colour)[[:space:]]')
if [ -n "$HITS" ]; then
    echo "Possible forbidden graphics library calls:"
    echo "$HITS"
    exit 1
fi
echo "OK: no forbidden built-in drawing calls found."
