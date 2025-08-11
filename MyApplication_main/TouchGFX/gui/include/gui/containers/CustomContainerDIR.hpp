#ifndef CUSTOMCONTAINERDIR_HPP
#define CUSTOMCONTAINERDIR_HPP

#include <gui_generated/containers/CustomContainerDIRBase.hpp>
#include <gui/screendir_screen/ScreenDIRView.hpp>

class CustomContainerDIR : public CustomContainerDIRBase
{
public:
    CustomContainerDIR();
    virtual ~CustomContainerDIR() {}

    virtual void initialize();

    void setText(const char* text);
    //void flexButtonClicked()override;
    void set_id(int x);
    void setFolderIcon();
    void setTXTfileIcon();
    void setBinaryfileIcon();
    void setUnknownfileIcon();

    void flexButton_DIRClicked()override;
protected:

private:
    int id;
    ScreenDIRView* view;
};

#endif // CUSTOMCONTAINERDIR_HPP
