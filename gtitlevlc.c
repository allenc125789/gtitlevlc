#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>


#define PROGRAM_NAME "gtitlevlc"
#define AUTHORS proper_name ("Allen Carson")


// Currently runs, bugs that have been found related to distro differences are found and fixed, between bazzite and debian.
// Working on error handling and optimization next...


char vlcCOMMAND[1024];
char pidCOMMAND[1024];
FILE *f;


//Find package manager, set commands based on it
int pkgMngDetect(){
    char env[120];
    //flatpak
    f = popen("which flatpak | tr -d '\\n'", "r");
    fgets(env, 120, f);
    pclose(f);
    if (strcmp(env, "\0") != 0){
        strcpy(vlcCOMMAND, "flatpak run org.videolan.VLC -Z -L -q --extraintf rc --rc-host localhost:4212 ");
        strcpy(pidCOMMAND, "flatpak ps --columns=application,pid | grep -i 'VLC' | awk '{print $NF}' | tr -d '\\n'");
        return 0;
    }
    //apt
    f = popen("which apt | tr -d '\n'", "r");
    fgets(env, 120, f);
    pclose(f);
    if (strcmp(env, "\0") != 0){
        strcpy(vlcCOMMAND, "vlc -Z -L -q --extraintf rc --rc-host localhost:4212 ");
        strcpy(pidCOMMAND, "pidof vlc | tr -d '\\n'");
        return 0;
    //Something else, defaults to apt based commands.
    } else{
        strcpy(vlcCOMMAND, "vlc -Z -L -q --extraintf rc --rc-host localhost:4212 ");
        strcpy(pidCOMMAND, "pidof vlc | tr -d '\\n'");
        return 0;
    }
}


//startVLC as child, get title from localhost
int startVLC(char *directory, char *output) {
    //Start VLC.
    printf("> Starting VLC...\n");
    char forkSTR[80] = " 2> /dev/null &";
    strcat(vlcCOMMAND, directory);
    strcat(vlcCOMMAND, forkSTR);
    pid_t pid = fork();
    //Child
    if (pid == 0) {
        int vlcRtnCode = system(vlcCOMMAND);
        if (vlcRtnCode == 0){
            printf("> VLC running on 127.0.0.1:4212...\n");
        }
        else {
            printf("Command execution failed or returned "
                   "non-zero: %d", vlcRtnCode);
        }
    }
    //Parent
    else {
        //Give VLC time to start.
        sleep(5);
        //Get VLC PID
        char *vlcPID = malloc(32);
        char *bufferPID = malloc(32);
        char titleOUT[2048];
        f = popen(pidCOMMAND, "r");
        fgets(vlcPID, 32, f);
        pclose(f);
        strcat(bufferPID, vlcPID);
        //Loop, exiting if PID becomes invalid.
        while (1) {
            f = popen(pidCOMMAND, "r");
            fgets(vlcPID, 32, f);
            fclose(f);
            if (strcmp(vlcPID, bufferPID) != 0){
                free(vlcPID);
                free(bufferPID);
                printf("> VLC stopped.\n");
                printf("> Exiting gtitlevlc.\n");
                return 0;
            }
            else{
                //Output title to file
                f = popen("bash -c \"exec 3<>/dev/tcp/127.0.0.1/4212; echo 'get_title' >&3; timeout 0.5 cat <&3 | sed '3q;d' | cut -c 3-\"", "r");
                fgets(titleOUT, 2048, f);
                pclose(f);
                f = fopen(output, "w");
                fprintf(f, titleOUT);
                fclose(f);
            }
            sleep(2);
            strcpy(vlcPID, "0");
        }
    }
}


int main() {
    printf("Starting gtitlevlc.\n");
    char mediaDIR[65];
    char username[33];

    //Find folder
    printf("> Selecting folder.\n");
    f = popen("zenity --file-selection --directory | tr -d '\n'", "r");
    fgets(mediaDIR, 65, f);
    pclose(f);
    if (strlen(mediaDIR) <= 1) {
        printf("> Exiting gtitlevlc...\n");
        exit(0);
    }
    
    //Find username, set path for outputFILE
    f = popen("whoami | tr -d '\n'", "r");
    fgets(username, 33, f);
    pclose(f);
    char outputFILE[40] = "/home/";
    char dirSTR[25] = "/Music/vlc-title.txt";
    strcat(outputFILE, username);
    strcat(outputFILE, dirSTR);

    //Set commands, start VLC.
    pkgMngDetect();
    startVLC(mediaDIR, outputFILE);

    //Program exits safely.
    return 0;
}
