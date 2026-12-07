#!/usr/bin/env -S mawk -f
# Filter and colorize compiler output; configuration and usage are documented below.
BEGIN {
    NO = 0
    YES = 1
    MULTIPLE_INCLUDE_GUARDS_HEADER = "Multiple include guards may be useful for:"
    MATCH_STRING = " error"
    MATCH_STRING_LENGTH = length(MATCH_STRING)

    if (YES) {# in color
        ANSI_ESCAPE = sprintf("%c", 27)
        ANSI_BRIGHT_CYAN = ANSI_ESCAPE "[38;2;0;255;255m"
        ANSI_BRIGHT_RED = ANSI_ESCAPE "[1;91m"
        ANSI_YELLOW = ANSI_ESCAPE "[1;93m"
        ANSI_RESET = ANSI_ESCAPE "[0m"
    }
    else {# in back and white
        ANSI_BRIGHT_CYAN = ""
        ANSI_BRIGHT_RED = ""
        ANSI_YELLOW = ""
        ANSI_RESET = ""
    }

    "pwd -P" | getline project_root
    close("pwd -P")

    if (YES) {
        allowed_include_roots = project_root 
    }
    else {# Test filtering by system include roots,known to produce the guard warning menssage
        allowed_include_roots = project_root ":/usr/include/"
    }
    root_count = split(allowed_include_roots, roots, ":")

    for (i = 1; i <= root_count; i++) {
        sub("/+$", "", roots[i])  # remove trailing '/'
    }
    if (NO) {# Show the configured include roots.
        print ANSI_YELLOW "Include guard warnings for:" ANSI_RESET
        for (i = 1; i <= root_count; i++) {
            printf "  %s\n", roots[i]
        }
        print "\n"
    }
}

#__________ coloring helpers __________

function is_word_char(ch) 
{
    return ch ~ /^[[:alnum:]_]$/
}

function highlight_errors(text,
         result, i, window_txt, match_txt) 
{
    result = ""
    for (i = 1; i <= length(text); ) {
        window_txt = tolower(substr(text, i, MATCH_STRING_LENGTH))
        if ( window_txt == MATCH_STRING) {
            match_txt = substr(text, i+1, MATCH_STRING_LENGTH-1)
            result = result substr(text,i,1) ANSI_BRIGHT_RED match_txt ANSI_RESET
            i += MATCH_STRING_LENGTH
        } else {
            result = result substr(text, i, 1)
            i++
        }
    }
    return result
}

function highlight_locations(text, 
        result, remainder, location, numbers, separator) {
    result = ""
    remainder = text

    while (match(remainder, /:[0-9]+(:[0-9]+)?[:,]/)) {
        result = result substr(remainder, 1, RSTART-1)
        location = substr(remainder, RSTART, RLENGTH)
        numbers = substr(location, 2, length(location)-2)
        separator = substr(location, length(location), 1)

        result = result ":" ANSI_BRIGHT_CYAN numbers ANSI_RESET separator
        remainder = substr(remainder, RSTART+RLENGTH)
    }

    return result remainder
}

#__________ guard report filtering __________

function path_is_allowed(path, i, root) {
    for (i = 1; i <= root_count; i++) {
        root = roots[i]
        if ((root == "/" && path ~ /^\//) ||
            path == root || index(path, root "/") == 1)
            return 1
    }
    return 0
}

function flush_guard_report() {
    if (has_allowed_entry)
        printf "%s", guard_report
    guard_report = ""
    has_allowed_entry = 0
}

#__________ The awk scanning loop, adds or flushes buffered output __________

$0 == MULTIPLE_INCLUDE_GUARDS_HEADER {
    in_guard_report = 1
    # append current line to 'guard_report' text buffer, including output record separator ORS
    guard_report = ANSI_YELLOW $0 ANSI_RESET ORS
    next
}

in_guard_report && /^\/[^:]*$/ {
    if (path_is_allowed($0)) {
        # Append this allowed path and ORS to the report buffer.
        guard_report = guard_report $0 ORS
        has_allowed_entry = 1
    }
    next
}

in_guard_report {
    flush_guard_report()
    in_guard_report = 0
}

{ print highlight_errors(highlight_locations($0)) }

END {
    if (in_guard_report)
        flush_guard_report()
}

# Filters GCC's output without changing the build command.
# Keeps missing-include-guard entries only for files under allowed include roots.
# Suppresses the report heading when no allowed entries remain.
# Prints the configured roots when the debug toggle is enabled.
# Passes the remaining compiler output, including the -H include trace, through.
# Highlights compiler error messages in bright red.
# Highlights source line and column numbers in bright cyan.
# Attention messages are in yellow.
#
# Usage (from project root): ./build.sh "$@" 2>&1 | ./postprocess.awk
# For duplicatable invokation of this script, use the absolute path
# like in:(bash)script: readonly POSTPROCESS="'absolute'/'path'/'to'/util/postprocess.awk"
#
