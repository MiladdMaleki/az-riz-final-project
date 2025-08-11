#include <gui/screendir_screen/ScreenDIRView.hpp>
#include <gui/containers/CustomContainerDIR.hpp>

CustomContainerDIR* itemList;
string xx,nn;

int selectedID=-1;
ScreenDIRView::ScreenDIRView()
{
}

void ScreenDIRView::setupScreen()
{
    ScreenDIRViewBase::setupScreen();
}

void ScreenDIRView::tearDownScreen()
{
    ScreenDIRViewBase::tearDownScreen();
}

void ScreenDIRView::setPathDIRscreen(const char* path)
{

    Unicode::strncpy(pathDIRBuffer, path, sizeof(pathDIRBuffer) / sizeof(pathDIRBuffer[0]));
    pathDIR.invalidate();
}
void ScreenDIRView::set_lsdir_container_sreen(vector<DIR_file_struct> ls_dir)
{
	deleteItems();
	int NUM_ITEMS=ls_dir.size();
	itemList= new CustomContainerDIR[NUM_ITEMS];
    int y = 0;
    for (int i = 0; i < NUM_ITEMS; i++)
    {
        itemList[i].setPosition(0, y, scrollableContainer_ls_dir.getWidth(), 60); // عرض برابر با scrollList
        scrollableContainer_ls_dir.add(itemList[i]);

        nn=ls_dir[i].name;
        itemList[i].setText(nn.c_str());
        itemList[i].set_id(i);

        //for types of selected item folder,txtFile,binaryFile,unknown
        if(ls_dir[i].type==folder)itemList[i].setFolderIcon();
        else if(ls_dir[i].type==txtFile) itemList[i].setTXTfileIcon();
        else if(ls_dir[i].type==binaryFile) itemList[i].setBinaryfileIcon();
        else itemList[i].setUnknownfileIcon();
        y += 60 + 10;
    }
    scrollableContainer_ls_dir.invalidate();
}

void ScreenDIRView::setID(int x)
{
  selectedID=x;
}
void ScreenDIRView::deleteItems()
{
	scrollableContainer_ls_dir.removeAll();
	scrollableContainer_ls_dir.invalidate();
    delete[] itemList;
}

int ScreenDIRView::getSelectedID()
{
	return selectedID;
}

void ScreenDIRView::goBackDIR()
{
  presenter->goBackDIR();
}



