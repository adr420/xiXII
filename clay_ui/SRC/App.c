#include "App.h"
#include "clay.h"

#include <stdarg.h>
#include <string.h>

void RenderDropDown(int n,...)
{

}

void RenderButton(const char *btn_txt, void*(*ClickHandler)(void*))
{
    Clay_TextElementConfig tcnf = (Clay_TextElementConfig){
        .fontId = 0,
        .fontSize = 16,
        .letterSpacing = 1,
        .lineHeight = 1,
        .textAlignment = CLAY_TEXT_ALIGN_CENTER,
        .textColor = {255,255,255,255},
        .hashStringContents = false,
        .hashStringContents = false,
        .userData = NULL,
        .wrapMode = CLAY_TEXT_WRAP_NONE
    };

    CLAY((Clay_ElementDeclaration){
        .id = btn_txt,
        .backgroundColor = {100,100,100,255},
        .layout = {
            .sizing = {
                .width = 100,
                .height = 50
            }
        },
        .cornerRadius = 10
    }){
        CLAY_TEXT(((Clay_String){.length=3,.chars=btn_txt}),&tcnf);
    };
}

void RenderHeader()
{
    CLAY((Clay_ElementDeclaration){
        .id = CLAY_ID("header"),
        .backgroundColor = {50,50,50,255},
        .layout = {
            .sizing = {
                .width.type = CLAY__SIZING_TYPE_GROW,
                .height = 100
            },
            .childAlignment = {
                .x = CLAY_ALIGN_X_LEFT,
                .y = CLAY_ALIGN_Y_CENTER
            },
            .padding = 20,
            .childGap = 20
        },
        .cornerRadius = 10
    }){
        RenderButton("File",NULL);
        RenderButton("Save",NULL);

        RenderButton("Exit",NULL);
    }
}

void RenderTabNav()
{
    CLAY({.id = CLAY_ID("tab_nav")});
}

void RenderEditor()
{
    CLAY({.id = CLAY_ID("editor")});
}

void RenderHome()
{
    CLAY((Clay_ElementDeclaration){
        .id = CLAY_ID("Home"),
        .layout = {
            .sizing = {
                .width = 800,
                .height = 800
            },
            .padding = {
                .top = 10,
                .left = 10,
                .right = 10
            }
        },
        .backgroundColor = {25,25,25,255}
    })
    {
        RenderHeader();
        RenderTabNav();
        RenderEditor();
    }
}