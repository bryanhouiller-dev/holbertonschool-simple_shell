#include "shell.h"

/**
 * strip_newline - Removes the trailing newline character from a string
 * @str: String to modify
 *
 * Return: Nothing
 */
static void strip_newline(char *str)
{
	size_t len;

	if (str == NULL)
		return;
	len = strlen(str);
	if (len > 0 && str[len - 1] == '\n')
		str[len - 1] = '\0';
}

/**
 * run_command - Forks a child process and executes a command with full path
 * @cmd: Command path (single word, no arguments)
 * @prog_name: Name of the shell program (av[0])
 *
 * Return: 0 on success, non-zero on failure
 */
static int run_command(char *cmd, char *prog_name)
{
	pid_t pid;
	int status;
	char *argv[2];

	argv[0] = cmd;
	argv[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return (1);
	}
	if (pid == 0)
	{
		if (execve(cmd, argv, environ) == -1)
		{
			perror(prog_name);
			_exit(127);
		}
	}
	else
	{
		if (wait(&status) == -1)
		{
			perror(prog_name);
			return (1);
		}
	}
	return (0);
}

/**
 * main - Simple shell version 0.1 entry point
 * @ac: Argument count
 * @av: Argument vector
 *
 * Return: Exit status
 */
int main(int ac, char **av)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;
	int interactive;

	(void)ac;
	interactive = isatty(STDIN_FILENO);

	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "($) ", 4);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		strip_newline(line);
		if (line[0] != '\0')
			run_command(line, av[0]);
	}

	free(line);
	return (0);
}
