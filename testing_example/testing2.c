#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Thread routine matching the required signature
void* compute_square(void* arg) {
    int* num = (int*)arg;
    int* result = malloc(sizeof(int)); // Dynamically allocate to safely pass out of thread
    
    *result = (*num) * (*num);
    
    printf("Thread: Calculated square of %d\n", *num);
    pthread_exit((void*)result); // Return the pointer to the main thread
}

int main() {
    pthread_t thread_id;
    int input_val = 5;
    void* thread_result;

    // 1. Create the thread
    if (pthread_create(&thread_id, NULL, compute_square, &input_val) != 0) {
        perror("Failed to create thread");
        return 1;
    }

    // 2. Wait for the thread to complete and catch its return value
    if (pthread_join(thread_id, &thread_result) != 0) {
        perror("Failed to join thread");
        return 1;
    }

    // Cast and use the returned data
    int* final_output = (int*)thread_result;
    printf("Main: Thread returned value: %d\n", *final_output);

    // Clean up allocated heap space
    free(final_output); 
    return 0;
}