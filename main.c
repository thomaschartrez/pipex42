/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/22 17:39:04 by tchartre          #+#    #+#             */
/*   Updated: 2024/03/26 10:29:51 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./pipex.h"

int	main(int argc, char **argv)
{
	int		pipe1[2];
	int		pipe2[2];
	pid_t	pid1;
	pid_t	pid2;

	if (argc != 5)
		return (printf("Error\n, invalid argument"));
	if (access(argv[2], R_OK))
		return (printf("Error\n, invalid argument"));
	if (access(argv[4], W_OK))
		return (printf("Error\n, invalid argument"));
	if (pipe(pipe1) == -1 || pipe(pipe2) == -1)
		return (printf("Error\n pipe crash"));
	pid1 = fork();
	pid2 = fork();
	if (pid1 == -1 || pid2 == -1)
	{
		close(pipe1[1]);
		close(pipe1[2]);
		close(pipe2[2]);
		close(pipe2[1]);
		return (printf("Error\n fork crash"));
	}
	waitpid(pid1, NULL, 0);
}

//ls | cd ..
// 1ERE etape cd..
//2EME etape ls res de etape 1