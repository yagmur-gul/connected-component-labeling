#include <stdio.h>
#include <stdlib.h>

// Function to find the minimum label of the neighbor cells (left and top)
int find_label(int **result, int i, int j) {
    int min_label = 128; // Initialize to a value greater than any possible label

    if (j > 0 && result[i][j-1] > 0) {  // Check the left neighbor
        min_label = result[i][j-1];
    }

    if (i > 0 && result[i-1][j] > 0) {   // Check the top neighbor
        if (result[i-1][j] < min_label) {
            min_label = result[i-1][j];
        }
    }
    // Return the minimum label found, or 0 if no valid neighbor exists
    return (min_label == 128) ? 0 : min_label;
}

// Function to merge connected components by updating labels
void merge_labels(int **result, int N, int M) {
    int flag; // Indicates if any label was updated

    do {
        flag = 0; // Reset flag for each iteration
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (result[i][j] > 0) { // Only process labeled cells
                    int min = result[i][j];

                    // Check all 4 neighbors (left, right, top, bottom)
                    if (j > 0 && result[i][j-1] > 0 && result[i][j-1] < min) {
                        min = result[i][j-1];
                    }
                    if (j < M-1 && result[i][j+1] > 0 && result[i][j+1] < min) {
                        min = result[i][j+1];
                    }
                    if (i > 0 && result[i-1][j] > 0 && result[i-1][j] < min) {
                        min = result[i-1][j];
                    }
                    if (i < N-1 && result[i+1][j] > 0 && result[i+1][j] < min) {
                        min = result[i+1][j];
                    }

                    // Update the label if a smaller label is found
                    if (min < result[i][j]) {
                        result[i][j] = min;
                        flag = 1; // Mark that an update occurred
                    }
                }
            }
        }
    } while (flag); // Repeat until no labels are updated
}

// Function to remap labels to a sequential range and assign colors
void fix_labels(int **result, int N, int M, int **colors) {
    int next = 1; // Start from label 1
    int label_map[M*N]; // Map original labels to new labels

    // Initialize label map
    for (int i = 0; i < M * N; i++) {
        label_map[i] = 0;
    }

    // Remap labels and assign colors
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (result[i][j] > 0) { // Process labeled cells
                if (label_map[result[i][j]] == 0) { // Assign a new label if not mapped
                    label_map[result[i][j]] = next;
                    colors[next][0] = (next * 140) % 256; // Red component
                    colors[next][1] = (next * 60) % 256;  // Green component
                    colors[next][2] = (next * 100) % 256; // Blue component
                    next++;
                }
                result[i][j] = label_map[result[i][j]]; // Update label
            }
        }
    }
}

int main() {
    FILE *inp, *out_txt, *out_ppm; // File pointers for input and output
    int N, M; // Dimensions of the grid
    int **grid, **result; // Input grid and labeled result
    int **colors; // Color array for labels

    inp = fopen("input.ppm", "r"); // Open input file
    if (inp == NULL) {
        printf("Error opening input file\n");
        return 1;
    }
    
    // Read the format identifier
    char format[3];
    if (fscanf(inp, "%2s", format) != 1) {
        printf("Error reading file format\n");
        fclose(inp);
        return 1;
    }
    if (format[0] != 'P' || format[1] != '1') {
        printf("Unsupported file format\n");
        fclose(inp);
        return 1;
    }
    
    if (fscanf(inp, "%d %d", &M, &N) != 2) {
        printf("Error reading grid dimensions\n");
        fclose(inp);
        return 1;
    }

    // Allocate memory for grids and color map
    grid = (int**)malloc(N * sizeof(int*));
    result = (int**)malloc(N * sizeof(int*));
    colors = (int**)malloc((M * N) * sizeof(int*));
    for (int i = 0; i < M * N; i++) {
        colors[i] = (int*)malloc(3 * sizeof(int));
    }

    for (int i = 0; i < N; i++) {
        grid[i] = (int*)malloc(M * sizeof(int));
        result[i] = (int*)malloc(M * sizeof(int));
        for (int j = 0; j < M; j++) {
            if (fscanf(inp, "%d", &grid[i][j]) != 1) { // Read values
                printf("Error reading pixel data\n");
                fclose(inp);
                return 1;
            }
            result[i][j] = 0; // Initialize result grid
        }
    }
    fclose(inp);

    int current = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j] == 1) { // Process only 1s
                int label = find_label(result, i, j);
                if (label == 0) { // No neighbor with a label
                    current++;
                    result[i][j] = current;
                } else { // Assign the minimum label
                    result[i][j] = label;
                }
            }
        }
    }
    
    merge_labels(result, N, M); // Merge connected components
    fix_labels(result, N, M, colors); // Remap labels and assign colors

    // Write labeled result to a text file
    out_txt = fopen("output.txt", "w");
    if (out_txt == NULL) {
        printf("Error opening output text file\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            fprintf(out_txt, "%d ", result[i][j]);
        }
        fprintf(out_txt, "\n");
    }
    fclose(out_txt);

    // Write the result as a PPM file
    out_ppm = fopen("output.ppm", "w");
    if (out_ppm == NULL) {
        printf("Error opening output PPM file\n");
        return 1;
    }

    fprintf(out_ppm, "P3\n%d %d\n255\n", M, N); // Write PPM header
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (result[i][j] > 0) { // Use assigned colors for labeled components
                fprintf(out_ppm, "%d %d %d ", colors[result[i][j]][0], colors[result[i][j]][1], colors[result[i][j]][2]);
            } else { // 0s are black
                fprintf(out_ppm, "0 0 0 ");
            }
        }
        fprintf(out_ppm, "\n");
    }
    fclose(out_ppm);

    // Free allocated memory
    for (int i = 0; i < N; i++) {
        free(grid[i]);
        free(result[i]);
    }
    free(grid);
    free(result);

    for (int i = 0; i < M * N; i++) {
        free(colors[i]);
    }
    free(colors);

    return 0;
}