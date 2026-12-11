#ifndef APP_UI_PAGE_H
#define APP_UI_PAGE_H

#include "app/ui/text_alignment.h"

struct UI_PAGE {
    char sz_line[3][96];
    enum TEXT_ALIGNMENT m_LineAlignment[3];
};

#endif /* APP_UI_PAGE_H */
