

#ifndef DIALOG_H
#define DIALOG_H

#include "FloatingWindow.h"

namespace nux
{

class Button;

class Dialog : public FloatingWindow
{
    public:
    Dialog(const char *WindowName = (""));
    virtual ~Dialog();

    protected:
    virtual void RecvOk()     = 0;
    virtual void RecvCancel() = 0;
    virtual void Start(bool StartModal);

    Button *m_OkButton;
    Button *m_CancelButton;
    HLayout *m_ButtonLayout;
};

}

#endif
