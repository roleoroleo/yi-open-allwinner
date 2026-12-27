#include "config.h"

static int open_conf_file(const char* filename);

void (*fconf_handler)(const char* key, const char* value);

static FILE *fp;

void ucase(char *string) {
    // Convert to upper case
    char *s = string;
    while (*s) {
        *s = toupper((unsigned char) *s);
        s++;
    }
}

void lcase(char *string) {
    // Convert to lower case
    char *s = string;
    while (*s) {
        *s = tolower((unsigned char) *s);
        s++;
    }
}

int init_config(const char* config_filename)
{
    if(open_conf_file(config_filename)!=0)
        return -1;

    return 0;
}

void stop_config()
{
    if(fp!=NULL)
        fclose(fp);
}

void config_set_handler(void (*f)(const char* key, const char* value))
{
    if (f != NULL)
        fconf_handler = f;
}

void config_parse()
{
    char buf[MAX_LINE_LENGTH];
    char key[128];
    char value[128];

    int parsed;

    if (fp == NULL)
        return;

    while (!feof(fp)) {
        fgets(buf, MAX_LINE_LENGTH, fp);
        if (buf[0]!='#') // ignore the comments
        {
            parsed=sscanf(buf, "%127[^=] = %127s", key, value);
            if (parsed==2 && fconf_handler!=NULL)
                (*fconf_handler)(key, value);
        }
    }
}

int config_replace(char *filename, char *key, char *value)
{
    char buf[MAX_LINE_LENGTH];
    char oldkey[128];
    char oldvalue[128];
    char *line;
    int parsed;
    FILE *fpf, *fpt;
    char tmpFile[256];
    char ukey[128];
    int ret = -1;
    int werr = 0;

    strcpy(ukey, key);
    ucase(ukey);

    fpf = fopen(filename, "r");
    if(fpf == NULL) {
        fprintf(stderr, "Can't open file \"%s\": %s\n", filename, strerror(errno));
        return -2;
    }

    // Same folder of the file, so that rename replaces it in one step
    snprintf(tmpFile, sizeof(tmpFile), "%s.tmp", filename);
    fpt = fopen(tmpFile, "w");
    if (fpt == NULL) {
        fprintf(stderr, "Can't open file \"%s\": %s\n", tmpFile, strerror(errno));
        fclose(fpf);
        return -3;
    }

    while (!feof(fpf)) {
        line = fgets(buf, MAX_LINE_LENGTH, fpf);
        if (line == NULL) break;
        if (buf[0] != '#') {
            parsed = sscanf(buf, "%127[^=] = %127s", oldkey, oldvalue);
            if((parsed == 2) && (strcasecmp(ukey, oldkey) == 0)) {
                snprintf(buf, sizeof(buf), "%s=%s\n", ukey, value);
                ret = 0;
            }
        }
        if (fputs(buf, fpt) == EOF) werr = 1;
    }

    if (fflush(fpt) != 0 || fsync(fileno(fpt)) != 0) werr = 1;
    if (fclose(fpt) != 0) werr = 1;
    fclose(fpf);

    // Keep the old file if the new one is not complete or not changed
    if (werr) {
        fprintf(stderr, "Can't write file \"%s\"\n", tmpFile);
        ret = -4;
    }
    if (ret == 0 && rename(tmpFile, filename) != 0) {
        fprintf(stderr, "Can't replace file \"%s\": %s\n", filename, strerror(errno));
        ret = -5;
    }
    if (ret != 0) remove(tmpFile);

    return ret;
}

static int open_conf_file(const char* filename)
{
    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Can't open file \"%s\": %s\n", filename, strerror(errno));
        return -1;
    }

    return 0;
}

void close_conf_file(FILE *fp)
{
    if (fp != NULL)
        fclose(fp);
    fp = NULL;
}
