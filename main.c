#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <stdlib.h>
#include <wchar.h>
#include <locale.h>

#define FILL_STRING(c, len) ({char *str = malloc((len + 1) * sizeof(char));if (str) {memset(str, (c), len);str[len] = '\0';}str;})

unsigned longestDirName(DIR *dirStream){
	struct dirent *en;
	unsigned longest=0;
	while((en = readdir(dirStream)) != NULL){
		unsigned dirNameLen = strlen((*en).d_name);
		if (dirNameLen>longest){
			longest = dirNameLen;
		}
	}
	rewinddir(dirStream);
	return longest;
}

void printDirBranch(DIR* dirStream, char* parentDirName,int depth){
	unsigned longest=longestDirName(dirStream);//this tracks the largest name in a list for formatting
	struct dirent *entry;
	char* dirName;
	unsigned dirNameLen;

	char child_path[1024];
	//this loops till all files are listed
	while((entry = readdir(dirStream)) != NULL){
		dirName=(*entry).d_name;
		dirNameLen=strlen(dirName);
		if ((dirName[0] == '.' && dirNameLen == 1) || (dirName[1] == '.' && dirName[0] == '.'  && dirNameLen == 2)) {
		continue;}
		if (depth>0){
			printf(FILL_STRING('-',depth));
			//wprintf(L"└");
		}
		printf("%s%s",dirName,FILL_STRING(' ',2));
		//calculate and print right amount of spaces 
		//This shows an advanced format specifier trick, %.*s allows us to add an amount of string but the char and max is set by the third argument
		printf("%.*s",longest - dirNameLen ,FILL_STRING(' ',255));
		//this part checks dirent type
		switch (entry->d_type){
			case DT_DIR:
				printf("d\n");
				
				snprintf(child_path, sizeof(child_path), "%s/%s", parentDirName, entry->d_name);
				
				DIR* childDirStream=opendir(child_path);
				//printf("\nRecusive call %s\n",child_path);
				//recursively call this fuction again
				printDirBranch(childDirStream,child_path,depth+1);

			break;
			case DT_REG:
				printf("f\n");
			break;
		}
		//directory listing finished so change line
		//printf("\n");//can't do this since recursiveness acts wierd
	}

}
// file lister (shushhh `ls -R`)
// INFO dirent = directory entry
int main (int argc, char* argv[]){
	setlocale(LC_ALL, "");
	char* directoryToList=NULL;
	DIR* direStream=NULL;
	if(argc > 1) directoryToList=argv[1];
	if(directoryToList == NULL) {
		directoryToList = "./";
		direStream= opendir(directoryToList);
	}
	else {direStream = opendir(directoryToList);}
	
	printDirBranch(direStream,directoryToList,0);
		
        return 0 ;
}
