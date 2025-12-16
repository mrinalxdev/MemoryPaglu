#include <stdio.h>
#include <stdlib.h>
#include "svd_compress.h"

void create_sample_image(const char *filename) {
    FILE *f = fopen(filename, "w");
    fprintf(f, "P2\n32 32\n255\n");

    for (int i = 0; i < 32; i++) {
        for (int j = 0; j < 32; j++) {
            int val = (i * 8 + j * 8) % 256;
            fprintf(f, "%d ", val);
        }
        fprintf(f, "\n");
    }
    fclose(f);
}

int main(int argc, char *argv[]) {
    printf("=== SVD Image Compression Demo ===\n\n");
    
    const char *input_file = "sample.pgm";
    if (argc < 2) {
        printf("No input file specified. Creating sample image...\n");
        create_sample_image(input_file);
    } else {
        input_file = argv[1];
    }
    
    printf("Loading image: %s\n", input_file);
    Matrix *img = load_pgm_image(input_file);
    if (!img) {
        printf("Failed to load image\n");
        return 1;
    }
    
    printf("Image size: %d x %d\n\n", img->rows, img->cols);
    
    int k_values[] = {1, 5, 10, 20};
    int num_tests = 4;
    
    for (int t = 0; t < num_tests; t++) {
        int k = k_values[t];
        if (k > img->rows || k > img->cols) continue;
        
        printf("--- Compression with k=%d singular values ---\n", k);
        
        Matrix *U;
        double *S;
        Matrix *V;
        svd_compress(img, &U, &S, &V, k);
        
        printf("Top %d singular values:\n", k > 5 ? 5 : k);
        for (int i = 0; i < k && i < 5; i++) {
            printf("  σ%d = %.2f\n", i+1, S[i]);
        }
        
        Matrix *compressed = reconstruct_from_svd(U, S, V, k);
        
        double ratio = compute_compression_ratio(img->rows, img->cols, k);
        double error = compute_frobenius_error(img, compressed);
        
        printf("Compression ratio: %.2fx\n", ratio);
        printf("Frobenius error: %.2f\n", error);
        
        char output_filename[256];
        sprintf(output_filename, "compressed_k%d.pgm", k);
        save_pgm_image(output_filename, compressed);
        printf("Saved to: %s\n\n", output_filename);
        
        free_matrix(U);
        free(S);
        free_matrix(V);
        free_matrix(compressed);
    }
    
    printf("Original image data (top-left 5x5):\n");
    print_matrix(img);
    
    free_matrix(img);
    
    printf("compression completed");
    printf("Generated files: compressed_k1.pgm, compressed_k5.pgm, etc.\n");
    
    return 0;
}