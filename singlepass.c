#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    FILE *f1, *f2, *f3, *f4, *f5;
    int lc, sa, pgmlen, len, k, len1, l = 0;
    char name[10], opnd[10], la[10], la1[10], mne[10], s1[10], mne1[10], cod1[10];
    char lcs[10];
    char sym[10], symaddr[10], sym1[10], symaddr1[10], obj1[10], obj2[10], s2[10], q[10], s3[10];

    f1 = fopen("input.txt", "r");
    f2 = fopen("optab2.txt", "r");
    f3 = fopen("symtab3.txt", "w+");
    f4 = fopen("symtab4.txt", "w+");
    f5 = fopen("output2.txt", "w+");

    if (!f1 || !f2 || !f3 || !f4 || !f5)
    {
        printf("Error opening files.\n");
        return 1;
    }

    fscanf(f1, "%s%s%s", la, mne, opnd);

    if (strcmp(mne, "START") == 0)
    {
        sa = atoi(opnd);
        strcpy(name, la);
        lc = sa;
    }
    else
    {
        sa = 0;
        lc = 0;
    }

    fscanf(f1, "%s%s%s", la, mne, opnd);

    while (strcmp(mne, "END") != 0)
    {
        if (strcmp(la, "**") != 0)
        {
            snprintf(lcs, 10, "%d", lc);
            fprintf(f4, "%s\t%s\n", la, lcs);
        }

        if (strcmp(mne, "RESW") == 0)
        {
            lc = lc + 3 * atoi(opnd);
        }
        else if (strcmp(mne, "RESB") == 0)
        {
            lc = lc + atoi(opnd);
        }
        else if (strcmp(mne, "BYTE") == 0)
        {
            strcpy(s2, "b");
            len = strlen(opnd);
            lc = lc + (len - 3);
            l = 0;
            for (k = 2; k < len - 1; k++)
            {
                q[l] = opnd[k];
                l = l + 1;
            }
            q[l] = '\0';
            fprintf(f5, "%s\t%s\n", q, s2);
        }
        else if (strcmp(mne, "WORD") == 0)
        {
            strcpy(s3, "w");
            lc = lc + 3;
            fprintf(f5, "%s\t%s\n", opnd, s3);
        }
        else
        {
            fscanf(f2, "%s%s", mne1, cod1);
            while (!feof(f2))
            {
                if (strcmp(mne1, mne) == 0)
                {
                    fprintf(f3, "%s\t%d\n", opnd, lc + 1);
                    fprintf(f5, "%s\t0000\n", cod1);
                    strcpy(la1, la);
                    lc = lc + 3;
                    break;
                }
                else
                {
                    fscanf(f2, "%s%s", mne1, cod1);
                }
            }
        }
        rewind(f2);
        fscanf(f1, "%s%s%s", la, mne, opnd);
    }

    rewind(f5);
    pgmlen = lc - sa;

    printf("H^%s^%d^00%d\n", name, sa, pgmlen);
    printf("T^");
    printf("00%d^%d", sa, pgmlen);

    fscanf(f5, "%s%s", obj1, obj2);
    while (fscanf(f5, "%s%s", obj1, obj2) != EOF)
    {
        if (strcmp(obj2, "0000") == 0)
        {
            printf("^%s%s", obj1, obj2);
        }
        else if (strcmp(obj2, "b") == 0)
        {
            printf("^");
            len1 = strlen(obj1);
            for (k = 0; k < len1; k++)
            {
                printf("%x", obj1[k]);
            }
        }
        else if (strcmp(obj2, "w") == 0)
        {
            printf("^%06d", atoi(obj1));
        }
    }

    rewind(f3);
    rewind(f4);

    while (fscanf(f3, "%s%s", sym, symaddr) != EOF)
    {
        while (fscanf(f4, "%s%s", sym1, symaddr1) != EOF)
        {
            if (strcmp(sym, sym1) == 0)
            {
                printf("\nT^%s^02^%s", symaddr, symaddr1);
                break;
            }
        }
        rewind(f4);
    }

    printf("\nE^00%d\n", sa);

    fclose(f1);
    fclose(f2);
    fclose(f3);
    fclose(f4);
    fclose(f5);

    return 0;
}
