#include "search.h"

/* TODO 1: bad-character дүрмийн right хүснэгтийг байгуул.
 * Байхгүй байт бүрт -1; байвал хамгийн сүүлийн индексийг хадгална.
 * Зорилт: O(256+m) хугацаа.
 */
void bm_build_rightmost(const unsigned char *pattern, size_t m,
                        ptrdiff_t right[256])
{
    for (int i = 0; i < 256; i++)
        right[i] = -1;

    if (pattern == NULL)
        return;

    for (size_t i = 0; i < m; i++)
        right[pattern[i]] = (ptrdiff_t)i;
    /* TODO: pattern-ийг ашиглан хүснэгтээ гүйцээ. */
}

/* TODO 2: Boyer-Moore-ийн bad-character хувилбарыг хэрэгжүүл.
 *
 * - search.h дахь оролт болон буцаах утгын гэрээг мөрдөнө.
 * - Pattern-ийг баруунаас зүүн тийш харьцуулна.
 * - Үл таарсан тэмдэгт болон right хүснэгтээр шилжилтээ тооцно.
 * - Алхам үргэлж эерэг байна; size_t-ийн хасалт/нэмэлтийн хязгаарыг
 *   шалгана. m>n үед n-m гэж тооцохоос өмнө буцна.
 * - Бүтэн match бүрт emit(start, context) дуудна. Давхцсан олдцыг
 *   хадгалахын тулд бүтэн match-ийн дараа нэг байрлалаар шилжинэ.
 *
 * Энэ лабораторид good-suffix дүрэм шаардахгүй.
 * Бэлтгэл O(256+m), хайлтын хамгийн муу хугацаа O(n*m).
 * Нэмэлт санах ой O(256). Emit-ийн өөрийн ажлыг хугацаанд оруулаагүй.
 * main() аль хэдийн -i сонголтын нормчлолыг хийсэн байна.
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    if (m == 0 || pattern == NULL || emit == NULL ||
        (n > 0 && text == NULL) ||
        m > (size_t)PTRDIFF_MAX) {
        return SEARCH_BAD_ARGUMENT;
    }

    if (n == 0 || m > n)
        return SEARCH_OK;

    ptrdiff_t right[256];

    bm_build_rightmost(pattern, m, right);

    size_t i = 0;

    while (i <= n - m) {
        ptrdiff_t j = (ptrdiff_t)m - 1;

        while (j >= 0 &&
               pattern[j] == text[i + (size_t)j]) {
            j--;
        }

        if (j < 0) {
            if (emit(i, context) != 0)
                return SEARCH_OUTPUT_ERROR;

            /* Давхцсан хайлтыг хадгалахын тулд нэг байрлал шилжинэ. */
            i++;
        } else {
            unsigned char c = text[i + (size_t)j];

            ptrdiff_t shift = j - right[c];

            if (shift < 1)
                shift = 1;

            i += (size_t)shift;
        }
    }

     return SEARCH_OK;
}
