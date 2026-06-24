Much of this is cribbed from
https://github.com/GUNDAM-DUNE-Inputs/gudi-lbl-tdr25a/tree/main

Harvested Friday June 19

This wasn't actually a great way to start, I think.  Maybe.
Already too complex and too much indirection.

gundamFitter -d --scan -c ./inputs/config_minerva.yaml

# not an Asimov fit, I've got real data.
#gundamFitter -a -d --scan -c ./inputs/config_minerva.yaml	

Redirecting to a file isn't great bfor use with less, output has escape sequences and color.

root outputs/profiling_root/gundamFitter_config_minerva_Asimov_Scan_DryRun.root
