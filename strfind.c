#include <assert.h>
#include <stdio.h>

unsigned search_wrong(char *s, unsigned len) {
    if (len < 3)
        return len; // not found
    unsigned seen = 0;
    for (unsigned i = 0; i < len; i++) {
        char ch = s[i]; // других чтений s[...] не должно быть
        if (seen == 0 && ch == '+')
            seen = 1;
        else if (seen == 1 && ch == '+')
            seen = 2;
        else if (seen == 2 && ch == 'x')
            return i - 2; // found
        else
            seen = 0; // reset
    }
    return len; // not found
}

unsigned search(char *s, unsigned len) {
    if (len < 3)
        return len; // not found
    unsigned seen = 0;
    for (unsigned i = 0; i < len; i++) {
        char ch = s[i]; // других чтений s[...] не должно быть
        if (ch == '+')
            seen++;
        else if (seen >= 2 && ch == 'x')
            return i - 2; // found
        else
            seen = 0; // reset
    }
    return len; // not found
}

unsigned search_ref(char *s, unsigned len) {
    if (len < 3)
        return len;
    for (unsigned i = 0; i < len - 2; ++i) {
        if (s[i] == '+' && s[i + 1] == '+' && s[i + 2] == 'x')
            return i;
    }
    return len;
}

int main() {
    char s[LEN];
    // TODO: здесь нужно написать свои ограничения, которые гарантируют следующее:
    // TODO: функция `search(s, len)` возвращает индекс в `s` начала подстроки `++x`, если эта
    // подстрока есть в строке `s`, иначе возвращает `len`
    // TODO: подсказка: напишите вспомогательную неоптимальную функцию для этой же задачи
    assert(search(s, LEN) == search_ref(s, LEN));
    return 0;
}
