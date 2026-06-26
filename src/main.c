#include <genesis.h>
#include "game.h"

int main(bool hardReset)
{
    (void)hardReset;
    game_init();

    while (TRUE)
    {
        game_update();
        SYS_doVBlankProcess();
    }

    return 0;
}
