#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>

#define u64 uint64_t

#define DATA_LEN 256
#define TABLE_LEN (1 << 20)

typedef struct{
    char city[DATA_LEN];
    int temp_min;
    int temp_sum;
    int temp_max;
    int count;
    u64 hash;
}data_center;

char line[DATA_LEN];

u64 hashing(const char *input);
int compare(const void *a, const void *b);
int strint(char *p);

int main(int argc, char **argv){
    if(argc <= 1) return 1;

    data_center *center = calloc(TABLE_LEN, sizeof(data_center));
    if (!center) {
        perror("calloc");
        return 1;
    }

    FILE *data = fopen(argv[1], "r");

    if(data){
        char buffer_temperature[DATA_LEN] = {0};
        char buffer_city[DATA_LEN] = {0};

        while(fgets(line, sizeof line, data)){
            // memset(buffer_city, 0, DATA_LEN);
            // memset(buffer_temperature, 0, DATA_LEN);
            bool has_semicolon = false;
            line[strcspn(line, "\n")] = '\0';

            int ci = 0;
            int ti = 0;

            for(int i = 0; line[i] != '\0'; i++){
                if(line[i] == ';'){
                    has_semicolon = true;
                    continue;
                }
                if(has_semicolon){
                    if(ti < DATA_LEN - 1)
                        buffer_temperature[ti++] = line[i];
                }
                else{
                    if(ci < DATA_LEN - 1)
                        buffer_city[ci++] = line[i];
                }
            }

            buffer_city[ci] = '\0';
            buffer_temperature[ti] = '\0';
            ci = 0;
            ti = 0;

            u64 hash = hashing(buffer_city);
            u64 idx = hash % TABLE_LEN;

            int t = strint(buffer_temperature);

            while(1){
                if(center[idx].city[0] == '\0'){
                    strcpy(center[idx].city, buffer_city);
                    center[idx].hash = hash;

                    center[idx].temp_min = t;
                    center[idx].temp_max = t;
                    center[idx].temp_sum = t;
                    center[idx].count = 1;
                    break;
                }

                if(center[idx].hash == hash && strcmp(center[idx].city, buffer_city) == 0){
                    if(t < center[idx].temp_min) center[idx].temp_min = t;
                    if(t > center[idx].temp_max) center[idx].temp_max = t;

                    center[idx].temp_sum += t;
                    center[idx].count++;
                    break;
                }

                idx = (idx + 1) % TABLE_LEN;
            }
        }
    }
    else{
        printf("[Error]: fail to parse\n");
        return 1;
    }

    fclose(data);
    data_center *valid = malloc(TABLE_LEN * sizeof(data_center));
    int k = 0;

    for(int j = 0; j < TABLE_LEN; j++){
        if(center[j].count > 0){
            valid[k++] = center[j];
        }
    }

    qsort(valid, k, sizeof(data_center), compare);
    char *output = malloc(TABLE_LEN * 256);
    if (!output) {
        perror("malloc");
        return 1;
    }
    output[0] = '\0';
    char *p = output;

    printf("{");
    for(int j = 0; j < k; j++){
        double min = valid[j].temp_min * 0.1;
        double max = valid[j].temp_max * 0.1;
        double mean = (valid[j].temp_sum * 0.1) / valid[j].count;
        printf("%s=%.2lf/%.2lf/%.2lf",
               valid[j].city,
               min,
               mean,
               max);

        if(j < (k - 1)) printf(", ");
    }
    printf("}\n");

    free(output);
    free(valid);
    free(center);

    return 0;
}

u64 hashing(const char *input){
    u64 output = 5381;

    while(*input){
        output = ((output << 5) + output) + (unsigned char)*input;
        input++;
    }

    return output;
}

int compare(const void *a, const void *b){
    const data_center *da = a;
    const data_center *db = b;
    return strcmp(da->city, db->city);
}

int strint(char *p){
    int sign = 1;
    if(*p == '-'){
        sign = -1;
        p++;
    }

    int value = 0;
    while(*p != '.'){
        value = value * 10 + (*p - '0');
        p++;
    }

    p++;
    value = value * 10 + (*p - '0');

    value *= sign;

    return value;
}
