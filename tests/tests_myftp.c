/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** tests_myftp
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>

#include "../include/myftp.h"

Test(main_function, success)
{
    char *argv[] = {"./myftp", "21", "/srv/ftp"};
    cr_assert_eq(main(3, argv), 0);
}

Test(main_function, failure)
{
    char *argv[] = {"./myftp", "-help"};
    cr_assert_eq(main(2, argv), 84);
}

Test(print_help_function, correct_usage)
{
    char *argv[] = {"./myftp", "21", "/srv/ftp"};
    cr_assert_eq(print_help(3, argv), 0);
}

Test(print_help_function, incorrect_usage)
{
    char *argv[] = {"./myftp", "-help"};
    cr_assert_eq(print_help(2, argv), 84);
}

Test(print_help_function, missing_arguments)
{
    char *argv[] = {"./myftp"};
    cr_assert_eq(print_help(1, argv), 84);
}

Test(print_help_function, help_argument)
{
    char *argv[] = {"./myftp", "-help", "dummy"};
    cr_assert_eq(print_help(3, argv), 84);
}

Test(print_help_function, output_check, .init = cr_redirect_stdout)
{
    char *argv[] = {"./myftp", "-help", "dummy"};
    print_help(3, argv);
    cr_assert_stdout_eq_str("USAGE: ./myftp port path\n\tport is the port number on which the server socket listens\n\tpath is the path to the home directory for the Anonymous user\n");
}
