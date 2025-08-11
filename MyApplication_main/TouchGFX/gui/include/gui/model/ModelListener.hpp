#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <gui/model/Model.hpp>

class ModelListener
{
public:
    ModelListener() : model(0) {}
    
    virtual ~ModelListener() {}

    virtual void newtext(const char* str){}
    virtual int gety(){}
    virtual void setScrollSizeContainer(int numberOfLines){}
    virtual void setPathDIRscreen(const char* path){}
    virtual void set_lsdir_container_sreen(vector<DIR_file_struct> ls_dir){}
    virtual int getSelectedID(){}
    virtual void gotoScreenShowFile(){}
    virtual void gotoScreenShowBinaryFile(){}
    virtual void setID(int x){}
    void bind(Model* m)
    {
        model = m;
    }
protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
