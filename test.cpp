#include <iostream>
#include <cassert>
#include "MemoryBoard.h"

static void put(MemoryBoard& b, int x, int y, char s)
{
    bool ok = b.update_board(bgf::Move<char>(x, y, s)); 
    assert(ok);
    (void)ok;
}

int main()
{
    { 
        MemoryBoard b;
        put(b,0,0,'X'); put(b,0,1,'X'); put(b,0,2,'X');
        assert(b.is_win('X') && !b.is_win('O') && !b.is_draw());
    }
    { 
        MemoryBoard b;
        put(b,0,1,'O'); put(b,1,1,'O'); put(b,2,1,'O');
        assert(b.is_win('O'));
    }
    { 
        MemoryBoard b;
        put(b,0,0,'X'); put(b,1,1,'X'); put(b,2,2,'X');
        assert(b.is_win('X'));
    }
    { 
        MemoryBoard b;
        put(b,0,2,'O'); put(b,1,1,'O'); put(b,2,0,'O');
        assert(b.is_win('O'));
    }
    { 
       
        MemoryBoard b;
        put(b,0,0,'X'); put(b,0,1,'O'); put(b,0,2,'X');
        put(b,1,0,'X'); put(b,1,1,'O'); put(b,1,2,'O');
        put(b,2,0,'O'); put(b,2,1,'X'); put(b,2,2,'X');
        assert(b.is_draw() && !b.is_win('X') && !b.is_win('O'));
    }
    { 
        MemoryBoard b;
        put(b,1,0,'X'); put(b,1,1,'X'); put(b,1,2,'X');
        auto d = b.get_display_matrix();
        assert(d[1][0]=='?' && d[1][1]=='?' && d[1][2]=='?');
        assert(b.is_win('X'));
    }
    { 
        MemoryBoard b;
        put(b,0,0,'X');
        assert(!b.update_board(bgf::Move<char>(0,0,'O')));
        assert(!b.update_board(bgf::Move<char>(5,5,'X')));
        assert(!b.update_board(bgf::Move<char>(1,1,'Z')));
    }
    std::cout << "All tests passed\n";
    return 0;
}
