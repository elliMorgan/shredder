# Shredder


This is a personal project in which I implement my own version of the shred command. I am only 
uploading this recently, and neglected to provide documentation for this program. Note that it is 
likely more wise to use the shred command, as it is more widely tested and accepted.

```
shredder -h           
shredder: Repeatedly overwrite the provided files, making the recovery virtually impossible, 
even with specialized software, or very expensive hardware.

        -h, --help Display this message and exit.
        -t, --times Overwrite file/s N times instead of default(100).
        -p, --pad Pad the shredded file to N bytes instead of default(4096).
        -d, --delete Remove the file/s provided once shredding is complete.
        -i, --ignore-warnings Ignore the warnings and immediately destroy the files.
        -v, --verbose Display the current progress and status of the program.
        -r, --recurse Recurse through directories.
```

This can be compiled by running the following command
```
gmake -C src 
```
