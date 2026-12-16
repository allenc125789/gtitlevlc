#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define PROGRAM_NAME "gtitlevlc"
#define AUTHORS proper_name ("Allen Carson")

char vlcCOMMAND[1024];
char pidCOMMAND[1024];
FILE *f;

//sets commands depending on distro.
/*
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
*/

//Find env
int envCOMMAND(){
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
    } else{
        strcpy(vlcCOMMAND, "vlc -Z -L -q --extraintf rc --rc-host localhost:4212 ");
        strcpy(pidCOMMAND, "pidof vlc | tr -d '\\n'");
        return 0;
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
        //Give VLC time to start.
        sleep(3);
        //Get VLC PID
        char *vlcPID = malloc(32);
        char *bufferPID = malloc(32);
        char titleOUT[2048];
        f = popen(pidCOMMAND, "r");
        fgets(vlcPID, 32, f);
        pclose(f);
        strcat(bufferPID, vlcPID);

        printf("%s\n", vlcPID);

        while (1) {
            sleep(2);
            f = popen(pidCOMMAND, "r");
            fgets(vlcPID, 32, f);
            fclose(f);
            //compare current vlcPID to bufferPID
            printf("%s\n", vlcPID);
            printf("%s\n", bufferPID);
            printf("%d", strcmp(vlcPID, bufferPID));
            if (strcmp(vlcPID, bufferPID) != 0){
                return 0;
            }
            else{
                //Output title to file
//                f = popen("echo get_title | nc -w 1 localhost 4212 | sed '3q;d' | cut -c 3-", "r");
                f = popen("bash -c \"exec 3<>/dev/tcp/127.0.0.1/4212; echo 'get_title' >&3; timeout 0.5 cat <&3 | sed '3q;d' | cut -c 3-\"", "r");
                fgets(titleOUT, 2048, f);
                pclose(f);

                f = fopen(output, "w");
                printf("%s\n", titleOUT);
                fprintf(f, titleOUT);
                fclose(f);
            }
            strcpy(vlcPID, "0");

        }
        free(vlcPID);
    }
}


int main() {
    char mediaDIR[65];
    char username[33];

    //Find folder
    f = popen("zenity --file-selection --directory | tr -d '\n'", "r");
    fgets(mediaDIR, 65, f);
    pclose(f);
    if (strlen(mediaDIR) <= 1) {
        printf("exiting");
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

    //Set distro command and start VLC.
    envCOMMAND();
    startVLC(mediaDIR, outputFILE);

    return 0;
}

