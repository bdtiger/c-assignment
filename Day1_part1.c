#include <stdio.h>
#include <stdlib.h>

int comp(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int main(void)
{
    FILE *file = fopen("./input_files/input_day1.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }
    int first_array[1000];
    int second_array[1000];
    int count = 0;
    int first, second;

    // Reading each line from the file
    while (fscanf(file, "%d %d", &first, &second) == 2)
    {
        first_array[count] = first;
        second_array[count] = second;
        count++;
    }
    fclose(file);

    // Sorting both arrays in ascending order
    qsort(first_array, count, sizeof(int), comp);
    qsort(second_array, count, sizeof(int), comp);

    // Calculating total distance
    int total_diatance = 0;
    for (int i = 0; i < count; i++)
    {
        total_diatance += abs(first_array[i] - second_array[i]);
    }

    printf("Total distance: %d", total_diatance);

    return 0;
}
