// https://github.com/ruby/ruby/blob/v4.0.3/compile.c#L10814
// iseq_compile_each()関数の引数であるnodeの型の見方が分からなかった
// このコードをGDBで実行して、コメントでコンパイルエラーと書かれている行の次で止めて、gdb上で本当にエラーが出るか確認する
// コンパイル時には最適化の無効化(-O0オプション)が必要
// `gcc -O0 -g sample.c -o sample`

// パターンは4つ
// 1. NODE *p; ポインタが指す先、ポインタのどちらも変更可
// 2. const NODE *p; ポインタが指す先が変更不可(const)、ポインタは変更可
// 3. NODE *const p; ポインタが指す先は変更可、ポインタは変更不可(const)
// 4. const NODE *const p; ポインタが指す先、ポインタのどちらも変更不可

#include <stdio.h>

typedef struct {
    int value;
} NODE;

int main(void)
{
    NODE a = {1};
    NODE b = {2};

    // パターン1: 指す先もpも変更可
    NODE *p1 = &a;
    p1->value = 10;  // OK
    p1 = &b;         // OK

    // パターン2: 指す先が const、p は変更可
    const NODE *p2 = &a;
    // p2->value = 10;  // コンパイルエラー
    p2 = &b;            // OK

    // パターン3: 指す先は変更可、p が const
    NODE *const p3 = &a;
    p3->value = 10;  // OK
    // p3 = &b;         // コンパイルエラー

    // パターン4: 両方 const
    const NODE *const p4 = &a;
    // p4->value = 10;  // コンパイルエラー
    // p4 = &b;         // コンパイルエラー

    printf("p1->value=%d\n", p1->value);
    printf("p2->value=%d\n", p2->value);
    printf("p3->value=%d\n", p3->value);
    printf("p4->value=%d\n", p4->value);

    return 0;
}
