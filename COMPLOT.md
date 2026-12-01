# Using complot for plotting

The [complot command](https://github.com/pbosetti/complot) is a simple and extremely fast tool for plotting real time data from the command line. The tool reads data in CSV format, either from a file, or directly from a pipe (output of a running program). 

Complot home page reports instructions on how to install it and how to use it. Here, we want to briefly introduce its usage in the context of this project, as a quick tool to visualize and check the output of our programs.

> Note that complot is a general purpose plotting tool: you can use it with whichever language you want, whatever is your project. You just need to print the data in CSV format, and then pipe it to complot. 

The optional `main()` of the `cncpp::Program` class provides prints on standard output a CSV table of the program state, with the first row containing the column names. 

If we don't remember the column names, we can use `head` command, which prints the first 10 lines of the output:

```bash
build/program_test test.g | head
[ 10] G00 [  100.000,  100.000,  100.000] F    0 S   0 T01 M00 L173.21mm DT  0.00
[ 20] G01 [  100.000,  100.000,   50.000] F 1000 S5000 T01 M03 L 50.00mm DT  6.33
[ 30] G01 [  150.000,  100.000,   50.000] F 1000 S5000 T01 M00 L 50.00mm DT  6.33
[ 40] G01 [  150.000,  150.000,   50.000] F 1000 S5000 T01 M00 L 50.00mm DT  6.33
[ 50] G03 [  150.000,  200.000,   75.000] F 1000 S5000 T01 M00 L198.89mm DT 16.89
[ 60] G00 [  150.000,  200.000,  100.000] F 1000 S5000 T01 M00 L 25.00mm DT  0.00

n,t_tot,t,lambda,speed,x,y,z
20,0,0,0,0,100,100,100
20,0.001,0.001,4.9996484745745127e-08,0.2999789084744708,100,100,99.99999750017577
20,0.002,0.002,1.999859389829805e-07,0.5999578169489416,100,100,99.99999000070305
20,0.003,0.003,4.4996836271170613e-07,0.8999367254234123,100,100,99.99997750158187
20,0.004,0.004,7.99943755931922e-07,1.1999156338978831,100,100,99.9999600028122
20,0.005,0.005,1.2499121186436284e-06,1.4998945423723538,100,100,99.99993750439407
20,0.006,0.006,1.7998734508468245e-06,1.7998734508468246,100,100,99.99991000632745
20,0.007,0.007,2.4498277525415117e-06,2.0998523593212957,100,100,99.99987750861237
20,0.008,0.008,3.199775023727688e-06,2.3998312677957663,100,100,99.9998400112488
```

So the columns are `n,t_tot,t,lambda,speed,x,y,z`. Now we want to feed the output to two plot windows, one presenting the lambda and speed as a function of time, and the other presenting the tool position in 3D space. To do that, we first create two plot windows named `time` and `trace`:

```bash
complot time
complot trace
```

Then we can pipe the output of our program to the two plot windows, specifying `-` as a source (it means to read from standard input), and the names of the plot followed by a colon and the aesthetics:

```bash
build/program_test test.g | complot - time: --aes "x=t_tot y=lambda,speed" trace: --aes "x=x y=y z=z" --type 3dp
```

As an alternative, we could have defined the aesthetics when creating the plot windows:

```bash
complot time --aes "x=t_tot y=lambda,speed"
complot trace --aes "x=x y=y z=z" --type 3dp
build/program_test test.g | complot - time: trace:
```

The second version is more convenient if we want to re-use the same plot windows over and over.

Finally, note that the plot windows have an option (bottom of left panel) to copy the data to the clipboard as CSV, so that we can paste it in a spreadsheet or in a text file for further analysis or storage.


## Plotting from the `cnc` executable

We can use `complot` to create a live view of the `cnc` run:

```bash
build/cnc test.g machine.toml | complot - --create time: --aes "x=t_tot y=s,feedrate,acc" --create trace: --aes "x=xn y=yn z=zn" --type=3dl
```

where:

* `build/cnc test.g machine.toml | complot -` is the executable, *piping* its output to `complot`, which in turn reads from standard input (the `-` argument)
* `--create time: --aes "x=t_tot y=s,feedrate,acc"` creates a plot window named `time` with the specified aesthetics
* `--create trace: --aes "x=xn y=yn z=zn" creates a plot window named `trace` with the specified aesthetics
* `--type=3dl` specifies that the `trace` plot window is a 3D plot with lines connecting the points

## Windows notes

Complot is available for Linux, macOS and Windows. On Windows, though, the pipe operator `|` works differently than on Linux and macOS, so you cannot use the same command line as above.

In fact, on Windows the pipe operator only passes the output to the destination process after the source process has terminated. 

So, if you want to use complot on Windows, you have two options:

1. use a file as source, i.e. `build/program_test test.g > output.csv` and then `complot output.csv time: trace:` (using `output.csv` in place of `-` as source)
2. execute the program that generates data with the `--exec` option:

```bash
complot trace: --exec "build/program_test test.g"
```

Note though that with the current complot version you cannot use the same `--exec` option to feed two or more plot windows, so you shall rather repeat the `--exec` option for each plot window, like this:

```bash
complot trace: --exec "build/program_test test.g" time: --exec "build/program_test test.g"
```

which is actually **running the program twice**, which is not a problem if the program is fast enough, but it might be unfesible if the program takes a long time to run. 