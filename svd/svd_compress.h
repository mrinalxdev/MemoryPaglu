#ifndef SVD_COMPRESS_H
#define SVD_COMPRESS_H

typedef struct {
    double **data;
    int rows;
    int cols;
} Matrix;


Matrix* create_matrix(int rows, int cols);
void free_matrix(Matrix *m);
void print_matrix(Matrix *m);


void svd_compress(Matrix *input, Matrix **U, double **S, Matrix **V, int k);
Matrix* reconstruct_from_svd(Matrix *U, double *S, Matrix *V, int k);


Matrix* load_pgm_image(const char *filename);
void save_pgm_image(const char *filename, Matrix *img);


double compute_compression_ratio(int rows, int cols, int k);
double compute_frobenius_error(Matrix *original, Matrix *compressed);

#endif