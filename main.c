#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <stdlib.h>
#include <locale.h>

#define FILL_STRING(c, len) ({char *str = malloc((len + 1) * sizeof(char));if (str) {memset(str, (c), len);str[len] = '\0';}str;})
int DIRECTORY_DEPTH = 2;//Default global var for how deep we wanna go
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
//used to check if current entry is last
int isNextNull(DIR* dirStream,int dirsListed){
	struct dirent* entry = readdir(dirStream);
	if(entry==NULL){
		return 1;
	}
	rewinddir(dirStream);
	//loop till the resuming spot
	
	for(int i = 0;i<dirsListed-1;i++){
		entry = readdir(dirStream);
	}
	return 0;
}
void printDirBranch(DIR* dirStream, char* parentDirName,int depth){
	setlocale(LC_ALL, "en_US.UTF-8");
	unsigned longest=longestDirName(dirStream);//this tracks the largest name in a list for formatting
	struct dirent *entry;
	char* dirName;
	unsigned dirNameLen;
	char child_path[1024];
	unsigned dirsListed = 0;
	int loopedOnce = 0;//This turns true when all non-nested elements are ittrated over
loopStart:
	//this loops till all is listed
	while((entry = readdir(dirStream)) != NULL){
		//Keep track of how many listed yet
		dirsListed += 1;
		//skip all directories and continue till second loop.
		if (loopedOnce == 0 && entry->d_type == DT_DIR) continue;
		else if (loopedOnce == 1 && entry->d_type != DT_DIR) continue;
		dirName=(*entry).d_name;
		dirNameLen=strlen(dirName);
		//skip previous and current dots
		if ((dirName[0] == '.' && dirNameLen == 1) || (dirName[1] == '.' && dirName[0] == '.'  && dirNameLen == 2))continue;
		if (depth>0){

		//check if current itteration is last and print the elbow instead
			if(isNextNull(dirStream,dirsListed))	
			{
				for (int i =0;i<depth;i++){
					printf(" ");
				}

				printf("└─");
			}
			else {
				for (int i =0;i<depth;i++){
					printf("│");
				}
	
				printf("├─");}
		}
		printf("%s%s",dirName,"  ");
		//calculate and print right amount of spaces 
		//This shows an advanced format specifier trick, %.*s allows us to add an amount of string but the char and max is set by the third argument
		printf("%.*s",longest - dirNameLen ,FILL_STRING(' ',255));
		//this part checks dirent type
		switch (entry->d_type){
			case DT_DIR:
				if (loopedOnce > 0){
				printf("d\n");
				
				snprintf(child_path, sizeof(child_path), "%s/%s", parentDirName, entry->d_name);
				
				DIR* childDirStream=opendir(child_path);
				//printf("\nRecusive call %s\n",child_path);
				//recursively call this fuction again
				if (depth < DIRECTORY_DEPTH){
					printDirBranch(childDirStream,child_path,depth+1);
				}
				}
			break;
			case DT_REG:
				printf("f\n");
			break;
			default:
				printf("o\n");
			break;

		}
	}
	loopedOnce += 1;
	if (loopedOnce == 1){
		rewinddir(dirStream);
		goto loopStart;
	}

}
// file lister (shushhh `ls -R`)
// INFO dirent = directory entry
int main (int argc, char* argv[]){
	char* directoryToList=NULL;
	DIR* direStream=NULL;
	if(argc == 2) directoryToList=argv[1];
	if(argc == 3) {
		directoryToList= argv[1];
		DIRECTORY_DEPTH = atoi(argv[2]);
	}
	if(argc > 3){perror("Too many arguments."); return -1;}
	if(directoryToList == NULL) {
		directoryToList = "./";
		direStream= opendir(directoryToList);
	}
	else {direStream = opendir(directoryToList);}
	
	if (direStream == NULL){
		perror("Could not open directory.");
	}
	//printf("%s %d\n",directoryToList,DIRECTORY_DEPTH);

	printDirBranch(direStream,directoryToList,0);
		
        return 0 ;
}
