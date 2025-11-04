#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BASE 10000u
#define BASE_DIGITS 4

typedef struct {
    uint32_t *d;
    size_t n;
} Big;

static void trim(Big *x){
    while (x->n > 0 && x->d[x->n-1] == 0) x->n--;
}

static Big from_decimal(const char *s){
    size_t len = strlen(s);
    size_t cap = len / BASE_DIGITS + 2;
    Big x = { (uint32_t*)calloc(cap, sizeof(uint32_t)), 0 };
    for(size_t i=0;i<len;i++){
        char c = s[i];
        if (c < '0' || c > '9') continue;
        uint32_t carry = (uint32_t)(c - '0');
        for(size_t k=0;k<x.n;k++){
            uint32_t t = x.d[k]*10u + carry;
            x.d[k] = t % BASE;
            carry  = t / BASE;
        }
        if (carry){
            x.d[x.n++] = carry;
        } else if (x.n==0){
            x.n = 1; x.d[0]=0;
        }
    }
    trim(&x);
    if (x.n==0){ x.n=1; x.d[0]=0; }
    return x;
}

static Big big_mult(const Big *a, const Big *b){
    Big c;
    c.n = a->n + b->n + 1;
    c.d = (uint32_t*)calloc(c.n, sizeof(uint32_t));

    for(size_t i=0;i<a->n;i++){
        uint32_t carry = 0;
        for(size_t j=0;j<b->n;j++){
            size_t k = i + j;
            uint32_t prod = a->d[i] * b->d[j];
            uint32_t tmp  = c.d[k] + prod + carry;
            c.d[k] = tmp % BASE;
            carry  = tmp / BASE;
        }
        size_t k = i + b->n;
        uint32_t tmp = c.d[k] + carry;
        c.d[k] = tmp % BASE;
        carry  = tmp / BASE;
        while(carry){
            k++;
            uint32_t tmp2 = c.d[k] + carry;
            c.d[k] = tmp2 % BASE;
            carry  = tmp2 / BASE;
        }
    }
    trim(&c);
    if (c.n==0){ c.n=1; c.d[0]=0; }
    return c;
}

static uint32_t div_small_16(Big *x){
    uint32_t rem = 0;
    for(ssize_t i=(ssize_t)x->n-1;i>=0;i--){
        uint32_t cur = rem * BASE + x->d[i];
        x->d[i] = cur / 16u;
        rem     = cur % 16u;
    }
    trim(x);
    if (x->n==0){ x->n=1; x->d[0]=0; }
    return rem;
}

static void print_hex(const Big *src){
    static const char *HEX="0123456789abcdef";
    if (src->n==1 && src->d[0]==0){
        puts("0");
        return;
    }
    Big x = { (uint32_t*)calloc(src->n, sizeof(uint32_t)), src->n };
    memcpy(x.d, src->d, src->n*sizeof(uint32_t));
    size_t cap = x.n * BASE_DIGITS + 8;
    char *buf = (char*)malloc(cap);
    size_t m = 0;

    while(!(x.n==1 && x.d[0]==0)){
        uint32_t r = div_small_16(&x);
        if (m+1 >= cap){
            cap *= 2;
            buf = (char*)realloc(buf, cap);
        }
        buf[m++] = HEX[r];
    }
    for(ssize_t i=(ssize_t)m-1;i>=0;i--) putchar(buf[i]);
    putchar('\n');

    free(buf);
    free(x.d);
}

int main(int argc, char **argv){
    const char *A = (argc>=2)? argv[1] : "100000";
    const char *B = (argc>=3)? argv[2] : "100000";

    Big a = from_decimal(A);
    Big b = from_decimal(B);
    Big c = big_mult(&a, &b);

    print_hex(&c);

    free(a.d); free(b.d); free(c.d);
    return 0;
}
