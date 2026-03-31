#include <stdio.h>
#include <time.h>  //time
#include <unistd.h> // sleep
#include<stdlib.h>  // clearing screen

void fill_time(char *buffer, size_t size, int format);
void fill_date(char *buffer, size_t size);
int input_format();
void clear_screen();

int main(){
    char time[50], date[100];
    int format = input_format();

    while (1){
        fill_time(time, sizeof(time), format);
        fill_date(date, sizeof(date));
        clear_screen();
        printf("Current time : %s\n", time);
        printf("Date : %s\n", date);
        sleep(1);  //sleep for 1 second
    }
    return 0;
}

void clear_screen(){
    #ifdef _WIN32
      system("cls");
    #else
      system("clear");
    #endif
}

int input_format(){
    int format;
    printf("\nChoose the time format : ");
    printf("\n1. 24 Hour format");
    printf("\n2. 12 Hour format(default)");
    printf("\nMake a choice(1/2) : ");
    scanf("%d", &format);
    return format;
}

void fill_date(char *buffer, size_t size){
    time_t rawtime;
    struct tm *current_time;

    time(&rawtime);
    current_time = localtime(&rawtime);
    strftime(buffer, size, "%A %B %d %Y", current_time);
}

void fill_time(char *buffer, size_t size, int format){
    time_t rawtime;
    struct tm *current_time;

    time(&rawtime);
    current_time = localtime(&rawtime);

    if (format == 1){
        strftime(buffer, size, "%H:%M:%S %p", current_time);
    }
    else{
        strftime(buffer, size, "%I:%M:%S %p", current_time);
    }
}