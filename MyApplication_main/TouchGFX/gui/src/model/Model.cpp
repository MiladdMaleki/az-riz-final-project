#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#define sizeOfOneLineFont  30
FATFS fs;
FIL file;
FRESULT fres;
DIR dir;
FILINFO fno;

vector<string> courentDIR;
vector<DIR_file_struct>ls_dir;

int flagOfOnce=1;
int flag_Open_courent_DIR_after_return_from_screenOfShowFile=0;
int getID=0;

enum state{DIRstate,readTXT_FileState,readBinary_FileState};
state courentState;

//--------------TXT files--------------
string readedTXTFile_buffer="";
int flagOnceOpenFile=1;//init 1(file not opened yet)   0(file opened)
char bufferOfOneLine[24];//23 char +\0 =24
string  courentFileName="";
UINT bytesRead;
vector <DWORD>offsetsOfFile;
int indexScrolled=0;

//every screen have 8 lines

//--------------bynary files----------
/*
 * every screen has 5 line of 6 bytes     5*6=30bytes
 */
//every screen have 8 lines
int cnt_bufferOfBynaryFile=0;
const int numberOfBytes_in_oneLine=6,numberLines=5;
constexpr int numberBytesOfOnePage=numberOfBytes_in_oneLine*numberLines;
uint8_t bufferBytesReadedFromBinaryFile[numberBytesOfOnePage];
char showHex[7];


using namespace std;

Model::Model() : modelListener(0)
{

}

void Model::tick()
{
	  if(flagOfOnce)
	  {
	    initMount_function();
	   }
	  if(courentState==DIRstate)
	  {
		  DIRstate_function();
	  }
	  else if(courentState==readTXT_FileState)
	  {
		  readTXT_FileState_function();
	  }
	  else if(courentState==readBinary_FileState)
	  {
		  readBinary_FileState_function();
	  }
}

int Model::mountSD()
{
	fres = f_mount(&fs, "", 0);
	if (fres == FR_OK) {
		return 1;
	 }
	else
	{
        return 0;
	}
}

string Model::convertCourentDIRtoString()
{
	string result="";
	if(courentDIR.size()>=1)
	{
		for(auto a:courentDIR)
		{
			result+='/'+a;
		}
	}
    return result;

}

//for get type of selected item folder,txtFile,binaryFile,unknown
typeOfLsDir Model::getTypeSelectedItem(string name)
{
    if (fno.fattrib & AM_DIR)return folder;
    else {
        size_t dotPos = name.rfind('.');

        if (dotPos == string::npos)return unknown;

        string ext = name.substr(dotPos);
        if(ext == ".txt")return txtFile;
        else return binaryFile;
    }
}

//open courent dir and store (ls linux command) of directory in ls_dir
int Model::open_courent_DIR()
{
   ls_dir.clear();//clear last ls_courent  for new ls_courentdir in new directory
   fres = f_opendir(&dir,convertCourentDIRtoString().c_str());
   if (fres == FR_OK) {
       while (1) {
           fres = f_readdir(&dir, &fno);
           if (fres != FR_OK || fno.fname[0] == 0) break;

           //for ignore system and hidden file or folder
           if((fno.fattrib & AM_HID)||(fno.fattrib & AM_SYS))continue;

           DIR_file_struct b;
           b.name=fno.fname;
           b.type=getTypeSelectedItem(b.name);

           ls_dir.push_back(b);
           }
       f_closedir(&dir);
	   modelListener->set_lsdir_container_sreen(ls_dir);//refresh ui
	   modelListener->setPathDIRscreen(("/"+convertCourentDIRtoString()).c_str());//refresh path
       return 1;
   }
   else return 0;
}

int Model::goToInputedDIR(string DIR)
{
	if(DIR!="")courentDIR.push_back(DIR);
    return open_courent_DIR();
}

int Model::goBackDIR()
{
	if(courentDIR.size()>=1)
	{
      courentDIR.pop_back();
      return open_courent_DIR();
	}
	return 0;
}


string Model::convertCourentURLofFileToString()
{
	string result="";
	for(auto a:courentDIR)
	{
        result+='/'+a;
	}
	result+='/'+courentFileName;
    return result;
}
int Model::countOfLinesOfCourentFiles()
{

	int cnt=0;
	offsetsOfFile.clear();
	f_lseek(&file, 0);
	do
     {
    	offsetsOfFile.push_back(f_tell(&file));
    	cnt++;
	}while(f_gets(bufferOfOneLine,sizeof(bufferOfOneLine),&file));
	return cnt;
}
void Model::goToDIRstate()
{
	   f_close(&file);
	   courentState=DIRstate;
	   flag_Open_courent_DIR_after_return_from_screenOfShowFile=1;
	   flagOnceOpenFile=1;
	   offsetsOfFile.clear();
	   bufferOfOneLine[0]='\0';
	   courentFileName="";
}

void Model::back_bufferBytes_BinaryFile()
{
	cnt_bufferOfBynaryFile=max(cnt_bufferOfBynaryFile-1,0);
}
void Model::next_bufferBytes_BinaryFile()
{
	cnt_bufferOfBynaryFile++;
}
void Model::initMount_function()
{
	mountSD();
	courentState=DIRstate;
	open_courent_DIR();
	flagOfOnce=0;
}
void Model::DIRstate_function()
{

	  if(flag_Open_courent_DIR_after_return_from_screenOfShowFile==1)
	  {
		  open_courent_DIR();
		  flag_Open_courent_DIR_after_return_from_screenOfShowFile=0;
	  }

	  getID=modelListener->getSelectedID();
	  if(getID!=-1)
	  {
		  if(ls_dir[getID].type==folder)
		  {
			  goToInputedDIR(ls_dir[getID].name);
		  }
		  else if(ls_dir[getID].type==txtFile)
		  {
				courentState=readTXT_FileState;
				modelListener->gotoScreenShowFile();
				courentFileName=ls_dir[getID].name;
		  }
		  else if(ls_dir[getID].type==binaryFile)
		  {
				courentState=readBinary_FileState;
				modelListener->gotoScreenShowBinaryFile();
				courentFileName=ls_dir[getID].name;
		  }
		  //after clicked  reset value of  selestedID to -1
		  modelListener->setID(-1);
	  }
}
void Model::readTXT_FileState_function()
{
	  //-----------file state-------------
	  if(flagOnceOpenFile==1)
	  {
		  ls_dir.clear();

		  flagOnceOpenFile=0;
		  //first open for once
		  fres=f_open(&file,convertCourentURLofFileToString().c_str(), FA_READ);
	      modelListener->setScrollSizeContainer(countOfLinesOfCourentFiles());
	  }

	 indexScrolled=-1*modelListener->gety()/sizeOfOneLineFont;

     char res[20*23+1]="";
	 f_lseek(&file,offsetsOfFile[indexScrolled]);
     for(int i=0;i<20;i++)
     {
  	  if(f_gets(bufferOfOneLine,sizeof(bufferOfOneLine),&file)==NULL)break;
  	  strcat(res,bufferOfOneLine);
     }
	 modelListener->newtext(res);
}

void Model::readBinary_FileState_function()
{

	  if(flagOnceOpenFile==1)
	  {
		  cnt_bufferOfBynaryFile=0;
		  flagOnceOpenFile=0;
		  //first open for once
		  fres=f_open(&file,convertCourentURLofFileToString().c_str(), FA_READ);

	  }

	  /*
	   * every screen has 5 line of 6 bytes     5*6=30bytes
	   */
	  char res[20*23+1]="";
	  f_lseek(&file,cnt_bufferOfBynaryFile*(numberBytesOfOnePage));
	  fres = f_read(&file,bufferBytesReadedFromBinaryFile,numberBytesOfOnePage, &bytesRead);
	  if(bytesRead==0||fres != FR_OK)
	  {
		  cnt_bufferOfBynaryFile--;
	  }
	  else
	  {
	   bufferOfOneLine[0]='\0';
	   for(UINT i=0;i<bytesRead;i++)
		 {
		  if(i%numberOfBytes_in_oneLine==0){
				 if(bufferOfOneLine[0]!='\0')
				  {
				  strcat(res,bufferOfOneLine);
				  strcat(res,"\n");
				  bufferOfOneLine[0]='\0';
				  }
			  }
		  if(isprint(bufferBytesReadedFromBinaryFile[i]))
		  {
				sprintf(showHex, "%c,", (unsigned int)bufferBytesReadedFromBinaryFile[i]);
		  }
		  else
		  {
			sprintf(showHex, "\\x%02x,", (unsigned int)bufferBytesReadedFromBinaryFile[i]);
		  }
		  strcat(bufferOfOneLine,showHex);
		}
	   strcat(res,bufferOfOneLine);
	   strcat(res,"\n");
	   modelListener->newtext(res);
	}


}
