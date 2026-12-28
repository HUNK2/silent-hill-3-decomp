/* menu/menu_message_resources: 0x002b9fa0 to 0x002ba060. The grouping is a guess. */


#include "game/menu/menu_message_resources.h"
#include "game/menu/message_file.h"

int menu_load_item_messages(int arg0)
{
    int uVar1;
    int lVar2;

    lVar2 = message_load_file(2);
    if ((lVar2 != 0) && (arg0 != 0)) {
        uVar1 = (int)message_get_item_file();
        *(int *)arg0 = uVar1;
        uVar1 = (int)message_get_common_file();
        ((int *)arg0)[1] = uVar1;
    }
    return lVar2;
}

int menu_load_card_messages(char *arg0)
{
    int uVar1;
    int lVar2;

    lVar2 = message_load_file(4);
    if ((lVar2 != 0) && (arg0 != 0)) {
        uVar1 = (int)message_get_item_file();
        *(int *)arg0 = uVar1;
    }
    return lVar2;
}

int menu_get_notice_message(int mode)
{
    int result;
    switch (mode) {
    default:
        result = 6;
        break;
    case 1:
        result = 7;
        break;
    }
    return result;
}
