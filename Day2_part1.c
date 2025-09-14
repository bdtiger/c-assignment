#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

bool is_safe_report(int arr[], int len)
{
    if (len < 2)
        return true;

    bool is_increasing = arr[0] < arr[1];
    for (int i = 1; i < len; i++)
    {
        if (is_increasing)
        {
            if (arr[i] < arr[i - 1])
                return false;
        }
        else
        {
            if (arr[i] > arr[i - 1])
                return false;
        }

        int difference = abs(arr[i] - arr[i - 1]);
        if (difference < 1 || difference > 3)
            return false;
    }
    return true;
}

int main(void)
{
    FILE *file = fopen("./input_files/input_day2.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }
    int report_array[1000][10];
    int report_cols[1000] = {0};
    char line[1024];
    int row = 0;

    // Reading each line from the file
    while (fgets(line, sizeof(line), file) != NULL)
    {
        int col = 0;
        // splitting the line into tokens based on whitespace
        char *number = strtok(line, " \t\n");
        while (number != NULL)
        {
            report_array[row][col] = atoi(number);
            col++;
            number = strtok(NULL, " \t\n");
        }
        // Storing the number of integers found in this row
        report_cols[row] = col;
        row++;
    }
    fclose(file);

    // calculating the safe reports
    int safe_report_count = 0;
    for (int i = 0; i < row; i++)
    {
        bool is_safe = is_safe_report(report_array[i], report_cols[i]);
        if (is_safe)
            safe_report_count++;
    }

    printf("Total safe reports: %d", safe_report_count);
    return 0;
}
