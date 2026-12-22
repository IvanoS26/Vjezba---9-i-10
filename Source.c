#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define CUTOFF 20

void zamjeni(int X[], int i, int j);
void ExchangeSort(int X[], int N);
void SelectionSort(int X[], int N);
void InsertionSort(int X[], int N);
void BubbleSort(int X[], int N);
void ShellSort(int X[], int N);
void QuickSort(int X[], int N);
void quickSortRekurzivno(int X[], int lijevo, int desno);
void MergeSort(int X[], int N);
void mergeSortRekurzivno(int X[], int pomocni[], int lijevo, int desno);
void spoji(int X[], int pomocni[], int lijevo, int sredina, int desno);
void kopirajNiz(const int izvor[], int odrediste[], int N);

int main(void) {
    int velicine[] = { 100, 1000, 10000, 100000 };
    int brojTestova = sizeof(velicine) / sizeof(velicine[0]);

    srand((unsigned)time(NULL));

    for (int t = 0; t < brojTestova; t++) {
        int N = velicine[t];

        int* original = (int*)malloc(N * sizeof(int));
        int* kopija = (int*)malloc(N * sizeof(int));

        if (original == NULL || kopija == NULL) {
            printf("Greska!");
            free(original);
            free(kopija);
            return 1;
        }

        for (int i = 0; i < N; i++) {
            original[i] = rand();
        }

        printf("\n--- N = %d ---\n", N);

        int t_prije, t_poslije;

        kopirajNiz(original, kopija, N);
        t_prije = GetTickCount();
        ExchangeSort(kopija, N);
        t_poslije = GetTickCount();
        printf("Exchange sort: %lu ms\n",(t_poslije - t_prije));

        kopirajNiz(original, kopija, N);
        t_prije = GetTickCount();
        SelectionSort(kopija, N);
        t_poslije = GetTickCount();
        printf("Selection sort: %lu ms\n",(t_poslije - t_prije));

        kopirajNiz(original, kopija, N);
        t_prije = GetTickCount();
        InsertionSort(kopija, N);
        t_poslije = GetTickCount();
        printf("Insertion sort: %lu ms\n",(t_poslije - t_prije));

        kopirajNiz(original, kopija, N);
        t_prije = GetTickCount();
        BubbleSort(kopija, N);
        t_poslije = GetTickCount();
        printf("Bubble sort: %lu ms\n",(t_poslije - t_prije));

        kopirajNiz(original, kopija, N);
        t_prije = GetTickCount();
        ShellSort(kopija, N);
        t_poslije = GetTickCount();
        printf("Shellsort: %lu ms\n",(t_poslije - t_prije));

        kopirajNiz(original, kopija, N);
        t_prije = GetTickCount();
        QuickSort(kopija, N);
        t_poslije = GetTickCount();
        printf("Quicksort: %lu ms\n",(t_poslije - t_prije));

        kopirajNiz(original, kopija, N);
        t_prije = GetTickCount();
        MergeSort(kopija, N);
        t_poslije = GetTickCount();
        printf("Mergesort: %lu ms\n",(t_poslije - t_prije));

        free(original);
        free(kopija);
    }

    return 0;
}

void zamjeni(int X[], int i, int j) {
    int temp = X[i];
    X[i] = X[j];
    X[j] = temp;
}

void ExchangeSort(int X[], int N) {
    int i, j;
    for (i = 0; i < N - 1; i++) {
        for (j = i + 1; j < N; j++) {
            if (X[j] < X[i]) {
                zamjeni(X, i, j);
            }
        }
    }
}

void SelectionSort(int X[], int N) {
    int i, j, min;
    for (i = 0; i < N - 1; i++) {
        min = i;
        for (j = min + 1; j < N; j++) {
            if (X[j] < X[min]) {
                min = j;
            }
        }
        zamjeni(X, i, min);
    }
}

void InsertionSort(int X[], int N) {
    int i, j, temp;
    for (i = 1; i < N; i++) {
        temp = X[i];
        j = i - 1;
        while (j >= 0 && temp < X[j]) {
            X[j + 1] = X[j];
            j--;
        }
        X[j + 1] = temp;
    }
}

void BubbleSort(int X[], int N) {
    int i, j;
    for (i = 0; i < N - 1; i++) {
        for (j = N - 1; j > i; j--) {
            if (X[j - 1] > X[j]) {
                zamjeni(X, j - 1, j);
            }
        }
    }
}

void ShellSort(int X[], int N) {
    int inkrementi[] = { 701, 301, 132, 57, 23, 10, 4, 1 };
    int brojInkrementa = sizeof(inkrementi) / sizeof(inkrementi[0]);

    for (int k = 0; k < brojInkrementa; k++) {
        int h = inkrementi[k];

        if (h >= N)
            continue;

        for (int i = h; i < N; i++) {
            int temp = X[i];
            int j = i;

            while (j >= h && X[j - h] > temp) {
                X[j] = X[j - h];
                j -= h;
            }

            X[j] = temp;
        }
    }
}

void QuickSort(int X[], int N) {
    quickSortRekurzivno(X, 0, N - 1);
}

void quickSortRekurzivno(int X[], int lijevo, int desno) {
    if (desno - lijevo + 1 <= CUTOFF) {
     
        for (int i = lijevo + 1; i <= desno; i++) {
            int temp = X[i];
            int j = i - 1;

            while (j >= lijevo && X[j] > temp) {
                X[j + 1] = X[j];
                j--;
            }

            X[j + 1] = temp;
        }
        return;
    }

    int sredina = lijevo + (desno - lijevo) / 2;

    if (X[lijevo] > X[sredina])
        zamjeni(X, lijevo, sredina);

    if (X[lijevo] > X[desno])
        zamjeni(X, lijevo, desno);

    if (X[sredina] > X[desno])
        zamjeni(X, sredina, desno);

    zamjeni(X, sredina, desno - 1);

    int pivot = X[desno - 1];

    int i = lijevo;
    int j = desno - 1;

    while (1) {
        while (X[++i] < pivot) {}
        while (X[--j] > pivot) {}

        if (i < j)
            zamjeni(X, i, j);
        else
            break;
    }

    zamjeni(X, i, desno - 1);

    quickSortRekurzivno(X, lijevo, i - 1);
    quickSortRekurzivno(X, i + 1, desno);
}

void MergeSort(int X[], int N) {
    int* pomocni = (int*)malloc((size_t)N * sizeof(int));

    if (pomocni == NULL) {
        printf("Greska pri alokaciji pomocnog niza!\n");
        return;
    }

    mergeSortRekurzivno(X, pomocni, 0, N - 1);

    free(pomocni);
}

void mergeSortRekurzivno(int X[], int pomocni[],
    int lijevo, int desno) {

    if (lijevo >= desno)
        return;

    int sredina = lijevo + (desno - lijevo) / 2;

    mergeSortRekurzivno(X, pomocni, lijevo, sredina);
    mergeSortRekurzivno(X, pomocni, sredina + 1, desno);

    spoji(X, pomocni, lijevo, sredina, desno);
}

void spoji(int X[], int pomocni[],
    int lijevo, int sredina, int desno) {

    int i = lijevo;
    int j = sredina + 1;
    int k = lijevo;

    while (i <= sredina && j <= desno) {
        if (X[i] <= X[j]) {
            pomocni[k++] = X[i++];
        }
        else {
            pomocni[k++] = X[j++];
        }
    }

    while (i <= sredina) {
        pomocni[k++] = X[i++];
    }

    while (j <= desno) {
        pomocni[k++] = X[j++];
    }

    for (i = lijevo; i <= desno; i++) {
        X[i] = pomocni[i];
    }
}

void kopirajNiz(const int izvor[], int odrediste[], int N) {
    for (int i = 0; i < N; i++) {
        odrediste[i] = izvor[i];
    }
}