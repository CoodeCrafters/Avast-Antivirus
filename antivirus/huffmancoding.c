#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    char ch;
    int freq;
    struct Node *left, *right;
};

struct MinHeap {
    int size;
    int capacity;
    struct Node **array;
};

struct Node* createNode(char ch, int freq) {
    struct Node *node = (struct Node*)malloc(sizeof(struct Node));
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

struct MinHeap* createMinHeap(int capacity) {
    struct MinHeap *heap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (struct Node**)malloc(capacity * sizeof(struct Node*));
    return heap;
}

void swapNodes(struct Node **a, struct Node **b) {
    struct Node *t = *a;
    *a = *b;
    *b = t;
}

void minHeapify(struct MinHeap *heap, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap->size && heap->array[left]->freq < heap->array[smallest]->freq)
        smallest = left;
    if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq)
        smallest = right;

    if (smallest != i) {
        swapNodes(&heap->array[i], &heap->array[smallest]);
        minHeapify(heap, smallest);
    }
}

struct Node* extractMin(struct MinHeap *heap) {
    struct Node *min = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    minHeapify(heap, 0);
    return min;
}

void insertMinHeap(struct MinHeap *heap, struct Node *node) {
    heap->size++;
    int i = heap->size - 1;
    heap->array[i] = node;

    while (i > 0 && heap->array[(i - 1) / 2]->freq > heap->array[i]->freq) {
        swapNodes(&heap->array[i], &heap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

int isLeaf(struct Node *node) {
    return !(node->left) && !(node->right);
}

struct Node* buildHuffmanTree(char chars[], int freq[], int n) {
    struct MinHeap *heap = createMinHeap(n);
    int i;

    for (i = 0; i < n; i++)
        heap->array[i] = createNode(chars[i], freq[i]);
    heap->size = n;

    for (i = (heap->size - 2) / 2; i >= 0; i--)
        minHeapify(heap, i);

    while (heap->size > 1) {
        struct Node *left = extractMin(heap);
        struct Node *right = extractMin(heap);

        struct Node *parent = createNode('$', left->freq + right->freq);
        parent->left = left;
        parent->right = right;

        insertMinHeap(heap, parent);
    }

    return extractMin(heap);
}

void printCodes(struct Node *root, int code[], int top, char chars[], char codes[][MAX], int n) {
    int i, j;

    if (root->left) {
        code[top] = 0;
        printCodes(root->left, code, top + 1, chars, codes, n);
    }

    if (root->right) {
        code[top] = 1;
        printCodes(root->right, code, top + 1, chars, codes, n);
    }

    if (isLeaf(root)) {
        for (i = 0; i < n; i++) {
            if (chars[i] == root->ch) {
                for (j = 0; j < top; j++)
                    codes[i][j] = code[j] + '0';
                codes[i][top] = '\0';
                break;
            }
        }
    }
}

int main() {
    int n, i;

    printf("Enter number of characters: ");
    scanf("%d", &n);

    char chars[n];
    int freq[n];
    char codes[n][MAX];

    printf("Enter characters and their frequencies:\n");
    for (i = 0; i < n; i++) {
        printf("Character %d: ", i + 1);
        scanf(" %c", &chars[i]);
        printf("Frequency of '%c': ", chars[i]);
        scanf("%d", &freq[i]);
    }

    struct Node *root = buildHuffmanTree(chars, freq, n);

    int code[MAX];
    printCodes(root, code, 0, chars, codes, n);

    printf("\nHuffman Codes:\n");
    printf("Character\tFrequency\tCode\n");
    for (i = 0; i < n; i++)
        printf("   %c\t\t   %d\t\t%s\n", chars[i], freq[i], codes[i]);

    int totalBits = 0;
    int fixedBits = 0;
    int bitsPerChar = 1;
    while ((1 << bitsPerChar) < n) bitsPerChar++;

    for (i = 0; i < n; i++) {
        int len = 0;
        while (codes[i][len] != '\0') len++;
        totalBits += freq[i] * len;
        fixedBits += freq[i] * bitsPerChar;
    }

    printf("\nTotal bits with Huffman coding  = %d\n", totalBits);
    printf("Total bits with fixed-length (%d bits/char) = %d\n", bitsPerChar, fixedBits);
    printf("Compression ratio = %.2f%%\n", (1.0 - (double)totalBits / fixedBits) * 100);

    return 0;
}