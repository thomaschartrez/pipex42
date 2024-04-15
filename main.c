/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/22 17:39:04 by tchartre          #+#    #+#             */
/*   Updated: 2024/04/15 17:59:33 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./pipex.h"

void	free_comm(char **cmd)
{
	int	i;

	i = 0;
	while (cmd[i] != NULL)
	{
		//free(cmd[i]);
		i++;
	}
	//free(cmd);
}

int	main(int argc, char **argv)
{
	int		pipe1[2];
	int		entre;
	int		sortie;
	pid_t	pid1;
	char	*cmd1[4];

	cmd1[0] = "wc";
	cmd1[1] = "-l";
	cmd1[2] = "Makefile";
	cmd1[3] = NULL;
	//char	**cmd2;
	char	*env[] = {NULL};

	entre = open(argv[1], O_RDONLY);
	if (entre < 0)
		return (ft_printf("Error\nopen crash\n"));
	sortie = open(argv[4], O_RDWR);
	if (sortie < 0)
		return (ft_printf("Error\nopen crash\n"));
	if (argc != 5)
		return (ft_printf("Error\ninvalid argument\n"));
	if (access(argv[1], R_OK))
		return (ft_printf("Error\ninfile cannot be read or does'nt exist\n"));
	if (access(argv[4], W_OK))
		return (ft_printf("Error\ncannot write in outfile or does'nt exist\n"));
	if (pipe(pipe1) == -1)
		return (ft_printf("Error\n pipe crash"));
	pid1 = fork();
	if (pid1 == -1)
	{
		close(pipe1[1]);
		close(pipe1[2]);
		return (printf("Error\n fork crash"));
	}
	if (pid1 == 0)
	{
		close(pipe1[0]);
		dup2(sortie, 1);
		execve("/bin/wc", cmd1, env);
        // char *arg[] = {"wc", "-l", "Makefile", NULL};
        // execve("/usr/bin", arg, env);
		close(pipe1[1]);
	}
	waitpid(pid1, NULL, 0);
	free_comm(cmd1);
//	free_comm(cmd2);
	return (0);
}
