
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>

#define API_URL "https://api.aredl.net/v2/api/aredl/levels?exclude_legacy=true&exclude_pending=true&exclude_removed=true"

typedef struct {
    char *data;
    size_t size;
} Response;

size_t write_callback(void *contents, size_t size,
                      size_t nmemb, void *userp) {
    size_t total = size * nmemb;
    Response *response = userp;

    char *new_data = realloc(response->data,
                             response->size + total + 1);

    if (!new_data) return 0;

    response->data = new_data;

    memcpy(response->data + response->size, contents, total);

    response->size += total;
    response->data[response->size] = '\0';

    return total;
}

void write_c_string(FILE *file, const char *str) {
    fputc('"', file);

    while (*str) {
        unsigned char ch = (unsigned char)*str++;

        switch (ch) {
            case '"':  fputs("\\\"", file); break;
            case '\\': fputs("\\\\", file); break;
            case '\n': fputs("\\n", file); break;
            case '\r': fputs("\\r", file); break;
            case '\t': fputs("\\t", file); break;
            default:   fputc(ch, file); break;
        }
    }

    fputc('"', file);
}

int main(void) {
    CURL *curl = curl_easy_init();

    if (!curl) return 1;

    Response response = {NULL, 0};

    curl_easy_setopt(curl, CURLOPT_URL, API_URL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode result = curl_easy_perform(curl);

    long status;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);

    curl_easy_cleanup(curl);

    if (result != CURLE_OK || status != 200) {
        fprintf(stderr, "API request failed\n");
        free(response.data);
        return 1;
    }

    cJSON *json = cJSON_Parse(response.data);
    free(response.data);

    if (!json) {
        fprintf(stderr, "Invalid JSON response\n");
        return 1;
    }

    cJSON *levels = json;

    if (cJSON_IsObject(json)) {
        levels = cJSON_GetObjectItemCaseSensitive(json, "data");
    }

    if (!cJSON_IsArray(levels)) {
        fprintf(stderr, "Unexpected API response format\n");
        cJSON_Delete(json);
        return 1;
    }

    FILE *file = fopen("levels.h", "w");

    if (!file) {
        perror("levels.h");
        cJSON_Delete(json);
        return 1;
    }

    int count = 0;

    fprintf(file, "const char *levels[] = {\n");

    cJSON *level;

    cJSON_ArrayForEach(level, levels) {
        cJSON *name = cJSON_GetObjectItemCaseSensitive(
            level, "name"
        );

        if (!cJSON_IsString(name) || !name->valuestring)
            continue;

        fprintf(file, "    ");
        write_c_string(file, name->valuestring);
        fprintf(file, ",\n");

        count++;
    }

    fprintf(file, "};\n");
    fprintf(file, "const int level_count = %d;\n", count);

    fclose(file);
    cJSON_Delete(json);

    printf("Successfully generated levels.h!\n");
    printf("Loaded %d levels.\n", count);

    return 0;
}

