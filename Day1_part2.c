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
    int max_number = 100000;
    int first_array[1000];
    int second_array[1000];
    int frequency_of_numbers[1000000] = {0};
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

    // Calculating frequency of each number in second_array
    for (int i = 0; i < count; i++)
    {
        if (second_array[i] >= 0 && second_array[i] < max_number)
            frequency_of_numbers[second_array[i]]++;
    }

    // Calculating similarity score
    int similarity_score = 0;
    for (int i = 0; i < count; i++)
    {
        similarity_score += frequency_of_numbers[first_array[i]] * first_array[i];
    }

    printf("Total similarity score: %d", similarity_score);

    return 0;
}
