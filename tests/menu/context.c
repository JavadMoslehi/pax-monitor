#include "app/menu/app_menu.h"
#include <assert.h>

static bool allow(void *obj, size_t size)
{
    assert(obj && size == sizeof(unsigned char));
    return ++*(unsigned char *)obj == 1;
}

static menu_result select_item(void *obj, size_t size)
{
    assert(obj && size == sizeof(int));
    ++*(int *)obj;
    return MENU_EXIT_ALL;
}

int main(void)
{
    int i;
    for (i = 0; i < 200; ++i) {
        int a = 0, b = 0;
        unsigned char visits = 0;
        Menu *root = menu_create_text(NULL, NULL, NULL, 0u, NULL, NULL, 0u);
        Menu *first = menu_add_sub_text(root, NULL, select_item, &a, sizeof(a),
                                        allow, &visits, sizeof(visits));
        Menu *second = menu_add_sub_text(root, NULL, select_item, &b, sizeof(b),
                                         NULL, NULL, 0u);
        assert(root && first && second);
        assert(!menu_add_sub_text(root, NULL, select_item, NULL, 1u, NULL, NULL, 0u));
        assert(!menu_add_sub_text(root, NULL, NULL, NULL, 0u, allow, &visits, 0u));
        assert(root->submenu.length == 2u);
        assert(menu_validate_guard(first) && menu_action(first) == MENU_EXIT_ALL);
        assert(!menu_validate_guard(first));
        assert(menu_validate_guard(second) && menu_action(second) == MENU_EXIT_ALL);
        menu_destroy_menu(root);
        assert(a == 1 && b == 1 && visits == 2);
    }
    return 0;
}
