#include <ctype.h>
#include <string.h>

#include "validacoes.h"

#define CPF_DIGIT_COUNT 11
#define PHONE_MIN_DIGITS 10
#define PHONE_MAX_DIGITS 11

static int isDigit(char character)
{
    return isdigit((unsigned char)character);
}

static int extractDigits(const char *text, const char *allowedSeparators,
                         char *digits, int capacity)
{
    int count = 0;
    for (const char *current = text; *current != '\0'; current++)
    {
        if (isDigit(*current))
        {
            if (count >= capacity)
            {
                return -1;
            }
            digits[count++] = *current;
        }
        else if (strchr(allowedSeparators, *current) == NULL)
        {
            return -1;
        }
    }
    return count;
}

static int isValidDomain(const char *domain)
{
    size_t length = strlen(domain);
    if (length == 0 || domain[0] == '.' || domain[length - 1] == '.')
    {
        return 0;
    }
    if (strchr(domain, '.') == NULL || strstr(domain, "..") != NULL)
    {
        return 0;
    }
    return 1;
}

int isValidEmail(const char *email)
{
    const char *at = strchr(email, '@');
    if (at == NULL || at == email || strchr(at + 1, '@') != NULL)
    {
        return 0;
    }
    for (const char *current = email; *current != '\0'; current++)
    {
        if (!isgraph((unsigned char)*current))
        {
            return 0;
        }
    }
    return isValidDomain(at + 1);
}

int isValidPhone(const char *phone)
{
    char digits[PHONE_MAX_DIGITS];
    int count = extractDigits(phone, " ()-", digits, PHONE_MAX_DIGITS);
    if (count < PHONE_MIN_DIGITS)
    {
        return 0;
    }
    return digits[0] != '0';
}

static int cpfCheckDigit(const char *digits, int length)
{
    int sum = 0;
    int weight = length + 1;
    for (int index = 0; index < length; index++)
    {
        sum += (digits[index] - '0') * weight--;
    }
    int remainder = (sum * 10) % 11;
    return remainder == 10 ? 0 : remainder;
}

static int allDigitsEqual(const char *digits, int length)
{
    for (int index = 1; index < length; index++)
    {
        if (digits[index] != digits[0])
        {
            return 0;
        }
    }
    return 1;
}

int isValidCpf(const char *cpf)
{
    char digits[CPF_DIGIT_COUNT];
    int count = extractDigits(cpf, ".-", digits, CPF_DIGIT_COUNT);
    if (count != CPF_DIGIT_COUNT || allDigitsEqual(digits, count))
    {
        return 0;
    }
    return cpfCheckDigit(digits, 9) == digits[9] - '0' &&
           cpfCheckDigit(digits, 10) == digits[10] - '0';
}
