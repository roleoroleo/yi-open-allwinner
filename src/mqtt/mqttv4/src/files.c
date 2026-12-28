#include "files.h"

/* Append to output the mp4 files of dir with name starting with filestart (max files);
   return the number of files */
static int findFiles(char *output, char *dir, char *filestart, int max)
{
    int num = 0;
    char *name;
    DIR *dp;
    struct dirent *entry;
    struct stat statbuf;

    if((dp = opendir(dir)) == NULL) {
        fprintf(stderr, "Cannot open directory: %s\n", dir);
        return 0;
    }

    chdir(dir);
    while((num < max) && ((entry = readdir(dp)) != NULL)) {
        lstat(entry->d_name, &statbuf);
        if(S_ISDIR(statbuf.st_mode)) {
            /* Found a directory, but ignore . and .. */
            if(strcmp(".", entry->d_name) == 0 ||
                strcmp("..", entry->d_name) == 0)
                continue;
        } else {
            if ((strlen(entry->d_name) >= 4) && (strcmp(&(entry->d_name[strlen(entry->d_name) - 4]), ".mp4") == 0)) {
                // Skip the 2 letters before the time, if present
                name = entry->d_name;
                if (strlen(name) == 14) name += 2;
                if (strncmp(name, filestart, strlen(filestart)) == 0) {
                    sprintf(output + strlen(output), "\"%s/%s\", ", dir, entry->d_name);
                    num++;
                }
            }
        }
    }
    chdir("..");
    closedir(dp);

    return num;
}

int getMp4Files(char *output, int gmt, int limit, time_t startTime, time_t endTime)
{
    time_t rawtime;
    struct tm *timeinfo;
    char sDir[15];
    char sFile[13];
    char s8601date[64];
    char s8601date_z[8];
    int i;
    int num = 0;

    chdir(RECORD_PATH);

    sprintf(output + strlen(output), "{\n\"start\":");

    // Use localtime to print "start"
    timeinfo=localtime(&startTime);
    if (strftime(s8601date, sizeof(s8601date), "%FT%T", timeinfo) == 0) {
        fprintf(stderr, "strftime returned 0");
        return -1;
    }
    if (strftime(s8601date_z, sizeof(s8601date_z), "%z", timeinfo) == 0) {
        fprintf(stderr, "strftime returned 0");
        return -1;
    }
    sprintf(output + strlen(output), "\"%s%c%c%c:%c%c\",\n\"end\":", s8601date,
            s8601date_z[0], s8601date_z[1], s8601date_z[2], s8601date_z[3], s8601date_z[4]);

    // Use localtime to print "end"
    timeinfo=localtime(&endTime);
    if (strftime(s8601date, sizeof(s8601date), "%FT%T", timeinfo) == 0) {
        fprintf(stderr, "strftime returned 0");
        return -1;
    }
    if (strftime(s8601date_z, sizeof(s8601date_z), "%z", timeinfo) == 0) {
        fprintf(stderr, "strftime returned 0");
        return -1;
    }
    sprintf(output + strlen(output), "\"%s%c%c%c:%c%c\",\n\"files\":[ ", s8601date,
            s8601date_z[0], s8601date_z[1], s8601date_z[2], s8601date_z[3], s8601date_z[4]);

    // All the files of each minute, from the last to the first; a minute without
    // files is skipped
    rawtime = endTime;
    for (i = 0; (i < limit) && (num < limit) && (rawtime >= (startTime - 60)); i++) {
        if (gmt == 1) {
            // Use gmt time to read record directories
            timeinfo=gmtime(&rawtime);
        } else {
            // Use localtime to read record directories
            timeinfo=localtime(&rawtime);
        }
        sprintf(sDir, "%dY%02dM%02dD%02dH", timeinfo->tm_year + 1900,
            timeinfo->tm_mon + 1, timeinfo->tm_mday, timeinfo->tm_hour);
        sprintf(sFile, "%02dM", timeinfo->tm_min);

        num += findFiles(output, sDir, sFile, limit - num);

        rawtime-=60;
    }

    if (num > 0) {
        output[strlen(output)-2] = ' ';
        output[strlen(output)-1] = '\0';
    }
    sprintf(output + strlen(output), "]\n}\n");

    return 0;
}
