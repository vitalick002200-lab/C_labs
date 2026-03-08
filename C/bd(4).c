#include <stdio.h>
#include <string.h>

void file_ext(char *input, char *output);
int open_file(char *in_name, char *out_name, FILE **fin, FILE **fout);
void process_file(FILE *fin, FILE *fout);

int main(int argc, char *argv[]) {
  char in_name[256], out_name[256];
  FILE *fin = NULL;
  FILE *fout = NULL;

  if (argc > 1) {             // chcp 65001
    strcpy(in_name, argv[1]); // & ".\bd(4).exe" "bd(4)_test.c"
  } else {
    printf("Enter the name of the starting file: ");
    fflush(stdout);
    scanf("%s", in_name);
  }

  file_ext(in_name, out_name);

  if (open_file(in_name, out_name, &fin, &fout)) {
    return 1;
  }

  printf("Files are ready.\n");
  process_file(fin, fout);

  fclose(fin);
  fclose(fout);
  return 0;
}

void file_ext(char *input, char *output) {
  strcpy(output, input);
  char *dot = strrchr(output, '.');
  if (dot != NULL) {
    strcpy(dot, ".cnm");
  } else {
    strcat(output, ".cnm");
  }
}

int open_file(char *in_name, char *out_name, FILE **fin, FILE **fout) {
  *fin = fopen(in_name, "r");
  if (*fin == NULL) {
    printf("Couldn't find the necessary file: %s\n", in_name);
    return 1;
  }

  *fout = fopen(out_name, "w");
  if (*fout == NULL) {
    printf("Couldn't find the necessary file: %s\n", out_name);
    fclose(*fin);
    return 1;
  }

  return 0;
}

void process_file(FILE *fin, FILE *fout) {
  int chr;
  int depth = 0;
  int inside_main = 0;
  int main_step = 0;

  while ((chr = fgetc(fin)) != EOF) {
    if (!inside_main) {
      if (chr == 'm' && main_step == 0)
        main_step = 1;
      else if (chr == 'a' && main_step == 1)
        main_step = 2;
      else if (chr == 'i' && main_step == 2)
        main_step = 3;
      else if (chr == 'n' && main_step == 3)
        main_step = 4;

      else if (main_step == 4) {
        if (chr == '{') {
          inside_main = 1;
          depth = 1;
          main_step = 0;
          continue;
        }
      }

      else if (main_step > 0 && main_step < 4) {
        if (chr == 'm')
          main_step = 1;
        else
          main_step = 0;
      }
    }

    if (inside_main) {
      if (chr == '{')
        depth++;
      else if (chr == '}')
        depth--;

      if (depth == 0)
        inside_main = 0;
    } else {
      fputc(chr, fout);
    }
  }
}
