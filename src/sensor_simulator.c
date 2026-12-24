#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE 1024
#define FIELD_COUNT 6

int main(int argc, char *argv[])
{
    FILE *inputFile;
    FILE *outputFile;

    char line[MAX_LINE];
    char *fields[FIELD_COUNT];

    int normalCount = 0;
    int alertCount = 0;
    int recordCount = 0;

    if (argc != 3)
    {
        printf("Usage: sensor_simulator.exe <input.csv> <output.csv>\n");
        return 1;
    }

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL)
    {
        printf("ERROR: Cannot open input file.\n");
        return 1;
    }

    outputFile = fopen(argv[2], "w");

    if (outputFile == NULL)
    {
        printf("ERROR: Cannot create output file.\n");
        fclose(inputFile);
        return 1;
    }

    /* Check CSV header */
    if (fgets(line, sizeof(line), inputFile) == NULL)
    {
        printf("ERROR: Input file is empty.\n");
        fclose(inputFile);
        fclose(outputFile);
        return 1;
    }

    line[strcspn(line, "\r\n")] = '\0';

    if (strcmp(line,
        "sample_id,timestamp,sensor,value,threshold,status") != 0)
    {
        printf("ERROR: Invalid CSV header.\n");
        fclose(inputFile);
        fclose(outputFile);
        return 1;
    }

    fprintf(outputFile,
        "sample_id,timestamp,sensor,value,threshold,status,simulated_state\n");

    /* Read sensor records */
    while (fgets(line, sizeof(line), inputFile) != NULL)
    {
        char *token;
        char *ptr;
        char *endptr;

        double value;
        double threshold;

        int i = 0;

        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0')
            continue;

        token = strtok(line, ",");

        while (token != NULL && i < FIELD_COUNT)
        {
            fields[i++] = token;
            token = strtok(NULL, ",");
        }

        if (i != FIELD_COUNT || token != NULL)
        {
            printf("ERROR: Invalid CSV record.\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }

        /* Check missing fields */
        for (i = 0; i < FIELD_COUNT; i++)
        {
            if (fields[i][0] == '\0')
            {
                printf("ERROR: Missing field in record.\n");
                fclose(inputFile);
                fclose(outputFile);
                return 1;
            }
        }

        /* Validate numeric value */
        errno = 0;
        value = strtod(fields[3], &endptr);

        if (endptr == fields[3] || *endptr != '\0' || errno == ERANGE)
        {
            printf("ERROR: Invalid sensor value.\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }

        /* Validate threshold */
        errno = 0;
        threshold = strtod(fields[4], &endptr);

        if (endptr == fields[4] || *endptr != '\0' || errno == ERANGE)
        {
            printf("ERROR: Invalid threshold value.\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }

        /* Constraint validation */
        if (value < 0 || threshold < 0)
        {
            printf("ERROR: Negative sensor value or threshold.\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }

        /* Simulated threshold logic */
        if (value <= threshold)
        {
            fprintf(outputFile,
                "%s,%s,%s,%s,%s,%s,NORMAL\n",
                fields[0], fields[1], fields[2],
                fields[3], fields[4], fields[5]);

            normalCount++;
        }
        else
        {
            fprintf(outputFile,
                "%s,%s,%s,%s,%s,%s,ALERT\n",
                fields[0], fields[1], fields[2],
                fields[3], fields[4], fields[5]);

            alertCount++;
        }

        recordCount++;
    }

    fclose(inputFile);
    fclose(outputFile);

    printf("\n===== SENSOR SIMULATOR RESULTS =====\n");
    printf("Total records : %d\n", recordCount);
    printf("NORMAL records: %d\n", normalCount);
    printf("ALERT records : %d\n", alertCount);
    printf("Output saved successfully.\n");

    return 0;
}