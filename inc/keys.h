/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 16:10:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KEYS_H
# define KEYS_H

# ifdef __APPLE__
#  define K_W 13
#  define K_A 0
#  define K_S 1
#  define K_D 2
#  define K_ESC 53
#  define K_TAB 48
#  define K_1 18
#  define K_2 19
#  define K_3 20
#  define K_4 21
#  define K_E 14
#  define K_ENTER 36
#  define K_SHIFT 257
#  define K_UP 126
#  define K_DOWN 125
#  define K_LEFT 123
#  define K_RIGHT 124
#  define K_SPACE 49
# else
#  define K_W 119
#  define K_A 97
#  define K_S 115
#  define K_D 100
#  define K_ESC 65307
#  define K_TAB 65289
#  define K_1 49
#  define K_2 50
#  define K_3 51
#  define K_4 52
#  define K_E 101
#  define K_ENTER 65293
#  define K_SHIFT 65505
#  define K_UP 65362
#  define K_DOWN 65364
#  define K_LEFT 65361
#  define K_RIGHT 65363
#  define K_SPACE 32
# endif

#endif
