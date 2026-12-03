/* This program calculates the sample number for beats and subdivisions.
 * It is based on a 48 kHz (48000 Hz) sample rate.
 * Samples, beats and subdivisions are printed in a text table.
 * Useful for hand coding timing for events that need to happen
 * with sample accurate timing. 
 * Enter the beats per minute, subdivisions per beat and the song length.
 * The program outputs to stdout and writes/overwrites to a text file. 
 * Compile with GCC: gcc -o beat_calulator beat_calculator.c
 * USE AT YOUR OWN RISK
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main() {
    const int one_second = 48000;
    int bpm;
    int sub;
    int num_seconds;

    printf("beats per minute: ");
    scanf("%d", &bpm);
    printf("subdivisions per beat: ");
    scanf("%d", &sub);
    printf("number of minutes: ");
    scanf("%d", &num_seconds);

    // Convert minutes to seconds
    int total_seconds = num_seconds * 60;

    // Calculate the total number of samples in the song
    int total_samples = total_seconds * one_second;

    // Calculate the duration of one beat in samples
    uint64_t beat_duration_samples = (one_second * 60) / bpm;

    // Calculate the duration of one subdivision in samples
    uint64_t subdivision_duration_samples = beat_duration_samples / sub;

    uint64_t  current_sample = 0;
    int beat = 1;
    int subdivision = 1;

// Open the file in write mode
    FILE *file = fopen("beat_log.txt", "w");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while(current_sample <= total_samples) {
        // Write to both stdout and the file
        fprintf(file, "Beat: %d Sub: %d Sample: %ld\n", beat, subdivision, current_sample);
        printf("Beat: %d Sub: %d Sample: %ld\n", beat, subdivision, current_sample);
        current_sample = current_sample + subdivision_duration_samples;
        if(subdivision < sub) {
            subdivision = subdivision + 1;
        } else {
            subdivision = 1;
            beat = beat + 1;
        }
    }

    // Close the file
    fclose(file);
    return 0;
}
