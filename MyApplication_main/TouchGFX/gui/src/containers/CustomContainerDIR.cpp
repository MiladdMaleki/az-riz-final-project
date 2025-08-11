#include <gui/containers/CustomContainerDIR.hpp>

int courrentId;
CustomContainerDIR::CustomContainerDIR()
{

}

void CustomContainerDIR::initialize()
{
    CustomContainerDIRBase::initialize();
}
void CustomContainerDIR::setText(const char* text)
{
	   Unicode::strncpy(this->nameOfFileDIRBuffer, text,sizeof(this->nameOfFileDIRBuffer) / sizeof(this->nameOfFileDIRBuffer[0]));
	   this->nameOfFileDIR.invalidate();
}

void CustomContainerDIR::flexButton_DIRClicked()
{
	courrentId=this->id;
	view->setID(this->id);
}

void CustomContainerDIR::setFolderIcon()
{

	this->iconOfContainer.setBitmap(touchgfx::Bitmap(6));
}
void CustomContainerDIR::setTXTfileIcon()
{
	this->iconOfContainer.setBitmap(touchgfx::Bitmap(12));

}
void CustomContainerDIR::setBinaryfileIcon()
{
	this->iconOfContainer.setBitmap(touchgfx::Bitmap(2));

}
void CustomContainerDIR::setUnknownfileIcon()
{
	this->iconOfContainer.setBitmap(touchgfx::Bitmap(13));

}

void CustomContainerDIR::set_id(int x)
{
	this->id=x;
}
