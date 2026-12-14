#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PROGRAM_NAME "gtitlevlc"
#define AUTHORS proper_name ("Allen Carson")

char vlcCOMMAND[1024];
char pidCOMMAND[1024];
FILE *f;

//sets commands depending on distro.
void distroCOMMAND(){
    //Find Distro
    char distro[33];
    f = popen("cat /etc/os-release | grep -i 'ID' | sed '2q;d' | sed -r 's/^.{3}//' | tr -d '\n'", "r");
    fgets(distro, 33, f);
    pclose(f);
    //Debian/Ubuntu based.
    if (strcmp(distro, "debian") == 0 || strcmp(distro, "ubuntu") == 0){
        strcpy(vlcCOMMAND, "vlc -Z -L -q --extraintf rc --rc-host localhost:4212 ");
        strcpy(pidCOMMAND, "pidof vlc | tr -d '\\n'");

    //Fedora based.
    } else if (strcmp(distro, "bazzite") == 0){
        strcpy(vlcCOMMAND, "flatpak run org.videolan.VLC -Z -L -q --extraintf rc --rc-host localhost:4212 ");
        strcpy(pidCOMMAND, "flatpak ps --columns=application,pid | grep -i 'VLC' | awk '{print $NF}'");
    }
}

//startVLC as child, get title from localhost
int startVLC(char *directory, char *output) {
    //Start VLC.
    char forkSTR[80] = " 2> /dev/null &";
    strcat(vlcCOMMAND, directory);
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
        char *vlcPID = malloc(21);
        char bufferPID[21];
        f = popen(pidCOMMAND, "r");
        fgets(vlcPID, 21, f);
        pclose(f);
        strcat(bufferPID, vlcPID);

        while (1) {
            sleep(2);
            strcpy(vlcPID, "0");

            f = popen(pidCOMMAND, "r");
            fgets(vlcPID, 21, f);
            fclose(f);
            //compare current vlcPID to bufferPID
            if (strcmp(vlcPID, bufferPID) != 0){
                return 0;
            }
            else{
                //Output title to file
                f = popen("echo get_title | nc -w 1 localhost 4212 | sed '3q;d' | cut -c 3-", "r");
                fgets(titleOUT, 2048, f);
                pclose(f);

                f = fopen(output, "w");
                fprintf(f, titleOUT);
                fclose(f);
            }

        }
        free(vlcPID);
    }
}


int main() {
    char mediaDIR[2048];
    char username[33];

    //Find folder
    f = popen("zenity --file-selection --directory | tr -d '\n'", "r");
    fgets(mediaDIR, 2048, f);
    if (strlen(mediaDIR) == 0) {
        exit(0);
    }
    pclose(f);

    //Find username, set path for outputFILE
    f = popen("whoami | tr -d '\n'", "r");
    fgets(username, 33, f);
    pclose(f);
    char outputFILE[] = "/home/";
    char dirSTR[] = "/Music/vlc-title.txt";
    strcat(outputFILE, username);
    strcat(outputFILE, dirSTR);

    //Set distro command and start VLC.
    distroCOMMAND();
    startVLC(mediaDIR, outputFILE);

    return 0;
}

