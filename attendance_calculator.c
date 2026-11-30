/*
 * Attendance Calculator
 * Beginner-friendly C project
 *
 * Features:
 * 1. Calculate attendance percentage
 * 2. Check whether attendance meets the required percentage
 * 3. Calculate how many consecutive classes must be attended to reach the target
 * 4. Calculate how many future classes can be missed while staying at/above target
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define INPUT_SIZE 100

/* Reads a whole number safely and repeats until the user enters a valid value. */
int read_integer(const char *prompt, int minimum, int maximum)
{
    char input[INPUT_SIZE];
    char *end_pointer;
    long value;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\nInput ended. Exiting.\n");
            exit(0);
        }

        value = strtol(input, &end_pointer, 10);

        /* Reject input containing no number or extra non-space characters. */
        if (end_pointer == input)
        {
            printf("Please enter a whole number.\n");
            continue;
        }

        while (*end_pointer == ' ' || *end_pointer == '\t' ||
               *end_pointer == '\n' || *end_pointer == '\r')
        {
            end_pointer++;
        }

        if (*end_pointer != '\0')
        {
            printf("Invalid input. Please enter only a whole number.\n");
            continue;
        }

        if (value < minimum || value > maximum)
        {
            printf("Enter a value from %d to %d.\n", minimum, maximum);
            continue;
        }

        return (int)value;
    }
}

void calculate_attendance(int attended, int total, double required_percentage)
{
    double percentage = ((double)attended / total) * 100.0;

    printf("\n----- Attendance Report -----\n");
    printf("Total classes  : %d\n", total);
    printf("Classes attended: %d\n", attended);
    printf("Classes missed : %d\n", total - attended);
    printf("Attendance     : %.2f%%\n", percentage);
    printf("Required       : %.2f%%\n", required_percentage);

    if (percentage >= required_percentage)
    {
        printf("Status         : Eligible (requirement met)\n");
    }
    else
    {
        printf("Status         : Below required attendance\n");
    }
}

void calculate_classes_to_attend(int attended, int total, double target)
{
    double target_fraction = target / 100.0;
    double needed;

    if (target >= 100.0)
    {
        if (attended == total)
            printf("You already have 100%% attendance.\n");
        else
            printf("To reach 100%%, you must attend every future class, "
                   "but missed classes cannot be erased.\n");
        return;
    }

    needed = (target_fraction * total - attended) /
             (1.0 - target_fraction);

    if (needed <= 0.0)
    {
        printf("You already meet the %.2f%% target.\n", target);
    }
    else
    {
        printf("Attend at least %.0f consecutive classes without missing "
               "any to reach %.2f%%.\n", ceil(needed), target);
    }
}

void calculate_classes_can_miss(int attended, int total, double target)
{
    double target_fraction = target / 100.0;
    double maximum_misses;

    if (target <= 0.0)
    {
        printf("At a 0%% target, there is no attendance limit.\n");
        return;
    }

    maximum_misses = ((double)attended / target_fraction) - total;

    if (maximum_misses < 0.0)
    {
        printf("You are already below %.2f%%. Attend future classes "
               "without missing any to improve.\n", target);
    }
    else
    {
        printf("You can miss at most %.0f additional classes and remain "
               "at/above %.2f%%, assuming no other classes are missed.\n",
               floor(maximum_misses), target);
    }
}

int main(void)
{
    int total_classes;
    int attended_classes;
    int menu_choice;
    int running = 1;
    double required_percentage;

    printf("=================================\n");
    printf("       ATTENDANCE CALCULATOR\n");
    printf("=================================\n");

    total_classes = read_integer("Enter total classes held (1-100000): ",
                                 1, 100000);

    attended_classes = read_integer("Enter classes you attended (0-total): ",
                                    0, total_classes);

    required_percentage = read_integer(
        "Enter required attendance percentage (0-100): ", 0, 100);

    while (running)
    {
        printf("\n========== MENU ==========\n");
        printf("1. Show attendance report\n");
        printf("2. Classes to attend to reach target\n");
        printf("3. Classes you can miss and still meet target\n");
        printf("4. Exit\n");

        menu_choice = read_integer("Choose an option (1-4): ", 1, 4);

        switch (menu_choice)
        {
            case 1:
                calculate_attendance(attended_classes, total_classes,
                                     required_percentage);
                break;

            case 2:
                calculate_classes_to_attend(attended_classes, total_classes,
                                            required_percentage);
                break;

            case 3:
                calculate_classes_can_miss(attended_classes, total_classes,
                                           required_percentage);
                break;

            case 4:
                running = 0;
                printf("Thank you for using Attendance Calculator!\n");
                break;
        }
    }

    return 0;
}
