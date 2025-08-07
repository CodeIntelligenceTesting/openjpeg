/* last review : october 29th, 2002 */

#ifndef _GETOPT_H_
#define _GETOPT_H_

typedef struct ci_option {
    const char *name;
    int has_arg;
    int *flag;
    int val;
} ci_option_t;

#define NO_ARG  0
#define REQ_ARG 1
#define OPT_ARG 2

extern int ci_opterr;
extern int ci_optind;
extern int ci_optopt;
extern int ci_optreset;
extern char *ci_optarg;

extern int ci_getopt(int nargc, char *const *nargv, const char *ostr);
extern int ci_getopt_long(int argc, char * const argv[], const char *optstring,
                           const ci_option_t *longopts, int totlen);
extern void ci_reset_options_reading(void);

#endif              /* _GETOPT_H_ */
