/*
Summary: reads colour pairs from stdin and reports their WCAG 2.2 AA and APCA contrast.
Description:
  A line is "foreground background[,background...] [large|ui] [label]". A colour
  is RRGGBB or RRGGBBAA, with or without '#'. Backgrounds are listed top to
  bottom and the last one is opaque. "large" is text of at least 18 point, or 14
  point bold; "ui" is what identifies a control, state or graphic.
  Exits 0 when every pair passes, 1 when one fails and 2 on a malformed line.
*/
#include <nexus.h>

#include <blaze_color.h>

#define B_CONTRAST_LINE_LENGTH 1024
#define B_CONTRAST_LARGE       "large"
#define B_CONTRAST_UI          "ui"
#define B_CONTRAST_TEXT        "text"

#define B_CONTRAST_OPAQUE              0xFFU
#define B_CONTRAST_MINIMUM_TEXT        4.5
#define B_CONTRAST_MINIMUM_LARGE_OR_UI 3.0

#define B_CONTRAST_EXIT_PASS      0
#define B_CONTRAST_EXIT_FAIL      1
#define B_CONTRAST_EXIT_MALFORMED 2

static boolean contrast_is_separator(char character) {
  return character == ' ' || character == '\t' || character == '\r';
}

/* Cuts the next word out of *cursor, or returns NULL when none is left. */
static char *contrast_word_next(char **cursor) {
  char *word;
  char *end;

  word = *cursor;

  for (;;) {
    if (!contrast_is_separator(*word)) {
      break;
    }

    ++word;
  }

  if (*word == '\0') {
    return NULL;
  }

  end = word;

  for (;;) {
    if (*end == '\0' || contrast_is_separator(*end)) {
      break;
    }

    ++end;
  }

  if (*end != '\0') {
    *end = '\0';
    ++end;
  }

  *cursor = end;

  return word;
}

/* Reads one colour and leaves *cursor after it. */
static boolean contrast_color_read(const char **cursor, uint32 *out) {
  const char *text;
  uint32      value;
  uint32      digits;
  int32       digit;

  text  = *cursor;
  value = 0U;

  if (*text == '#') {
    ++text;
  }

  for (digits = 0U; digits < 8U; ++digits) {
    digit = nexus_strings_character_hex_value(*text);

    if (digit < 0) {
      break;
    }

    value = (value << 4U) | (uint32)digit;
    ++text;
  }

  if (digits == 6U) {
    value = (value << 8U) | B_CONTRAST_OPAQUE;
  } else if (digits != 8U) {
    return FALSE;
  }

  *cursor = text;
  *out    = value;

  return TRUE;
}

/* Composites a comma-separated stack of backgrounds, listed top to bottom. */
static boolean contrast_background_read(const char **cursor, uint32 *out) {
  uint32 layer;
  uint32 below;

  if (!contrast_color_read(cursor, &layer)) {
    return FALSE;
  }

  if (**cursor != ',') {
    *out = layer;

    return (layer & B_CONTRAST_OPAQUE) == B_CONTRAST_OPAQUE;
  }

  ++*cursor;

  if (!contrast_background_read(cursor, &below)) {
    return FALSE;
  }

  *out = blaze_color_srgb_composite(layer, below);

  return TRUE;
}

/* Reports one line; returns the exit status it calls for. */
static int contrast_line_report(char *line, uint_large line_number) {
  char *cursor;
  char *foreground_word;
  char *background_word;

  const char *colors;
  const char *kind;
  const char *label;
  char       *word;

  uint32 foreground;
  uint32 background;

  real64  minimum;
  real64  ratio;
  boolean passed;
  boolean parsed;

  cursor          = line;
  foreground_word = contrast_word_next(&cursor);

  if (foreground_word == NULL) {
    return B_CONTRAST_EXIT_PASS;
  }

  background_word = contrast_word_next(&cursor);
  parsed          = background_word != NULL;

  if (parsed) {
    colors = foreground_word;
    parsed = contrast_color_read(&colors, &foreground) && *colors == '\0';
  }

  if (parsed) {
    colors = background_word;
    parsed = contrast_background_read(&colors, &background) && *colors == '\0';
  }

  if (!parsed) {
    NEXUS_PROGRAM_CHECK(
        nexus_stdio_stderr_write_formatted("line %lu: expected foreground and background, the last background opaque\n", (unsigned long)line_number));

    return B_CONTRAST_EXIT_MALFORMED;
  }

  kind    = B_CONTRAST_TEXT;
  minimum = B_CONTRAST_MINIMUM_TEXT;
  label   = cursor;
  word    = contrast_word_next(&cursor);

  if (word != NULL && (nexus_strings_string_equals(word, B_CONTRAST_LARGE) || nexus_strings_string_equals(word, B_CONTRAST_UI))) {
    kind    = word;
    minimum = B_CONTRAST_MINIMUM_LARGE_OR_UI;
    label   = cursor;
  } else if (word != NULL && *cursor != '\0') {
    /* The word was the start of the label: put back the separator that was cut. */
    word[nexus_strings_string_length_get(word)] = ' ';
  }

  foreground = blaze_color_srgb_composite(foreground, background);
  ratio      = blaze_color_srgb_wcag_contrast_get(foreground, background);
  passed     = ratio >= minimum;

  NEXUS_PROGRAM_CHECK(nexus_stdio_stdout_write_formatted("%s wcag=%.2f apca=%.1f #%06x on #%06x %s %s\n", passed ? "pass" : "fail", ratio,
                                                         blaze_color_srgb_apca_contrast_get(foreground, background), (unsigned int)(foreground >> 8U),
                                                         (unsigned int)(background >> 8U), kind, label));

  return passed ? B_CONTRAST_EXIT_PASS : B_CONTRAST_EXIT_FAIL;
}

int main(void) {
  char       line[B_CONTRAST_LINE_LENGTH];
  uint_large line_number;
  boolean    reached_eof;
  int        status;
  int        line_status;

  status      = B_CONTRAST_EXIT_PASS;
  line_number = 0U;

  for (;;) {
    NEXUS_PROGRAM_CHECK(nexus_stdio_stdin_read_line(line, NEXUS_SIZEOF(line), &reached_eof));

    if (reached_eof) {
      break;
    }

    ++line_number;
    line_status = contrast_line_report(line, line_number);
    status      = line_status > status ? line_status : status;
  }

  NEXUS_PROGRAM_CHECK(nexus_stdio_stdout_flush());

  return status;
}
