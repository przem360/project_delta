#ifndef LOG_H
#define LOG_H

/* Filename for the log file, written in the working directory. */
#define LOGFILE "delta.log"

/* Enables/disables logging at runtime (e.g. driven by settings.cfg's
 * `log=` key). Logging defaults to enabled. */
void log_set_enabled(int enabled);
int  log_is_enabled(void);

/* Appends one log entry. `format` is NOT a printf format string - it's a
 * short sequence of type markers, one per variadic argument, matching the
 * style used elsewhere in this project's drafts:
 *   's' -> const char *
 *   'd' -> int
 *   'f' -> double
 * Example: var_log("sd", "entering scene", scene_index);
 * Returns 0 on success, -1 if the log file couldn't be opened. Silently
 * does nothing (returns 0) if logging is currently disabled. */
int var_log(const char *format, ...);

/* Deletes the log file. Returns 0 on success (including "file didn't
 * exist"), non-zero on other errors. */
int clean_log(void);

#endif /* LOG_H */
