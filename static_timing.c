#include <stdio.h>

int main()
{
    double t_setup;
    double t_hold;
    double t_pd;
    double t_cd;
    double t_skew;
    double t_clk_q;

    double t_period;
    double max_frequency;

    double setup_required;
    double hold_required;

    printf("STATIC TIMING ANALYSIS\n");
    printf("======================\n");

    printf("\nEnter Setup Time (ns): ");
    scanf("%lf", &t_setup);

    printf("Enter Hold Time (ns): ");
    scanf("%lf", &t_hold);

    printf("Enter Propagation Delay (ns): ");
    scanf("%lf", &t_pd);

    printf("Enter Contamination Delay (ns): ");
    scanf("%lf", &t_cd);

    printf("Enter Clock Skew (ns): ");
    scanf("%lf", &t_skew);

    printf("Enter Clock-to-Q Delay (ns): ");
    scanf("%lf", &t_clk_q);

    printf("Enter Clock Period (ns): ");
    scanf("%lf", &t_period);

    /*
     * Setup constraint:
     *
     * Tclk >= Tclk-q + Tpd + Tsetup - Tskew
     */

    setup_required = t_clk_q + t_pd + t_setup - t_skew;

    /*
     * Hold constraint:
     *
     * Tclk-q + Tcd >= Thold + Tskew
     */

    hold_required = t_clk_q + t_cd - t_hold - t_skew;

    printf("\n\nTIMING ANALYSIS RESULTS");
    printf("\n=======================\n");

    printf("\nSetup Time          : %.2f ns", t_setup);
    printf("\nHold Time           : %.2f ns", t_hold);
    printf("\nPropagation Delay   : %.2f ns", t_pd);
    printf("\nContamination Delay : %.2f ns", t_cd);
    printf("\nClock Skew          : %.2f ns", t_skew);
    printf("\nClock-to-Q Delay    : %.2f ns", t_clk_q);
    printf("\nClock Period        : %.2f ns", t_period);

    printf("\n\nSetup Required Period : %.2f ns", setup_required);

    if (t_period >= setup_required)
    {
        printf("\nSetup Constraint : SATISFIED");
    }
    else
    {
        printf("\nSetup Constraint : VIOLATED");
    }

    printf("\n\nHold Slack : %.2f ns", hold_required);

    if (hold_required >= 0)
    {
        printf("\nHold Constraint : SATISFIED");
    }
    else
    {
        printf("\nHold Constraint : VIOLATED");
    }

    /*
     * Maximum operating frequency
     *
     * Fmax = 1 / minimum clock period
     */

    max_frequency = 1000.0 / setup_required;

    printf("\n\nMinimum Clock Period : %.2f ns", setup_required);
    printf("\nMaximum Operating Frequency : %.2f MHz", max_frequency);

    return 0;
}
