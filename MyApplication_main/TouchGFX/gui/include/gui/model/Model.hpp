#ifndef MODEL_HPP
#define MODEL_HPP

#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <iostream>
#ifdef __cplusplus
extern "C" {
#endif
#include "main.h"
#include "fatfs.h"
#ifdef __cplusplus
}
#endif
using namespace std;

typedef enum typeOfLsDir{
	folder,
	txtFile,
	binaryFile,
	unknown
};
typedef struct DIR_file_struct
{
	typeOfLsDir type;
	string name;
};


class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();

    int open_courent_DIR();
    void refreshUI();//main project
    int goBackDIR();
    int goToInputedDIR(string DIR);
    string convertCourentDIRtoString();
    int mountSD();

    string convertCourentURLofFileToString();
    void endStateFileANDresetvaluesOfFiles();//callback function of goback from filescreen to DIR screen
    int countOfLinesOfCourentFiles();
    void goToDIRstate();
    typeOfLsDir getTypeSelectedItem(string name);
    void back_bufferBytes_BinaryFile();
    void next_bufferBytes_BinaryFile();


	void initMount_function();
    void DIRstate_function();
    void readTXT_FileState_function();
    void readBinary_FileState_function();


protected:
    ModelListener* modelListener;
};

#endif // MODEL_HPP
