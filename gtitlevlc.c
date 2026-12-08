#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PROGRAM_NAME "gtitlevlc"
#define AUTHORS proper_name ("Allen Carson")

int main() {
    char mediaDIR[1024];
    char username[32];
    FILE *f;

    //Find folder
    f = popen("zenity --file-selection --directory | tr -d '\n'", "r");
    fgets(mediaDIR, 1024, f);
    if (strlen(mediaDIR) == 0) {
        exit(0);
    }
    pclose(f);

    //Find username, set path for outputFILE
    f = popen("whoami | tr -d '\n'", "r");
    fgets(username, 32, f);
    pclose(f);
    char outputFILE[] = "/home/";
    char dirSTR[] = "/Music/vlc-title.txt";
    strcat(outputFILE, username);
    strcat(outputFILE, dirSTR);

    //startVLC as child, get title from localhost
    char vlcCOMMAND[1024] = "vlc -Z -L -q --extraintf rc --rc-host localhost:4212 ";
    char forkSTR[60] = " 2> /dev/null &";
    strcat(vlcCOMMAND, mediaDIR);
    strcat(vlcCOMMAND, forkSTR);
    pid_t pid = fork();
    //Child
    if (pid == 0) {
        int vlcRtnCode = system(vlcCOMMAND);
        if (vlcRtnCode == 0){
            printf("VLC started...");
        }
        else {
            printf("Command execution failed or returned "
                   "non-zero: %d", vlcRtnCode);
        }
    }
    //Parent
    else {
        //Get VLC PID
        char titleOUT[2048];
        char *vlcPID = malloc(20);
        char bufferPID[20];
        f = popen("pidof vlc | tr -d '\n'", "r");
        fgets(vlcPID, 20, f);
        pclose(f);
        strcat(bufferPID, vlcPID);

        while (1) {
            //Output title to file
            sleep(2);
            strcpy(vlcPID, "0");

            f = popen("pidof vlc | tr -d '\n'", "r");
            fgets(vlcPID, 20, f);
            fclose(f);
            //compare current vlcPID to bufferPID
            if (strcmp(vlcPID, bufferPID) != 0){
                return 0;
            }
            else{
                f = popen("echo get_title | nc -w 1 localhost 4212 | sed '3q;d' | cut -c 3-", "r");
                fgets(titleOUT, 2048, f);
                pclose(f);

                f = fopen(outputFILE, "w");
                fprintf(f, titleOUT);
                fclose(f);
            }

        }
        free(vlcPID);
    }
    return 0;
}
