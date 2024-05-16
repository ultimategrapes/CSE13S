#include "mathlib.h"

#include <math.h>
#include <stdio.h>
#define EPSILON 1e-14
//int factorial(int x) {
//  if (x == 0) {
//    return 1;
// } else {
//   return x * factorial(x - 1);
// }
//}
double Abs(double x) {
    if (x < 0) {
        return -(x);
    } else {
        return x;
    }
}

/*
 * Compute the square root of x >= 0.
 */
double Sqrt(double x) {
    if (x < 0) {
        return nan("nan");
    }
    double old = 0.0;
    double new = 1.0;

    while (Abs(old - new) > EPSILON) {
        old = new;
        new = 0.5 * (old + (x / old));
    }

    return new;
}

/*
 * Compute the sine of x.
 */
double Sin(double x) {
    x = fmod(x, 2 * M_PI);
    double ss = x;
    double summy = 0;
    int index = 0;
    while (Abs(ss) > EPSILON) {
        summy += ss;
        index++;
        ss *= -x * x / (2 * index * (2 * index + 1));
        //double currentcrament = pow(x, power) / factorial(power);
        //summy += currentcrament * pow(-1, index);
        //printf("sgn current: %f\n", pow(-1, index));
        //power += 2;
        //index++;
    }
    return summy;
}

/*
 * Compute the cosine of x.
 */
double Cos(double x) {
    x = fmod(x, 2 * M_PI);
    double cc = 1;
    double summy = 0;
    int index = 0;
    while (Abs(cc) > EPSILON) {
        summy += cc;
        index++;
        cc *= -x * x / (2 * index * (2 * index - 1));
    }
    return summy;
}
/*
 * Compute the tangent of x.
 *
 * NOTE:
 * Tan(M_PI / 2) will not be undefined for two reasons:
 * (1) the IEEE 754 double precision standard cannot perfectly represent
 *     pi in binary; and
 * (2) the Taylor-Maclaurin series used to approximate Cos(pi/2) will not
 *     converge to 0.
 *  Therefore, it will instead to converge to a very, very small
 *  number resulting in a very, very large value of Tan(pi/2).
 */
double Tan(double x) {
    return Sin(x) / Cos(x);
}
