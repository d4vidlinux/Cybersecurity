# Port Scanner

This is a Port Scanner developed in C to assist in identifying active and potentially vulnerable ports.

Inspired by the `nmap` tool.


### HELP 

Displays only the help screen, providing instructions on how to properly use the `Port Scanner` tool.

```bash
Usage: ./main <IP> [options]

Basic options:

-h      help screen
-p      specifies a port to scan
-s      configure a start port. (Default: 0)
-l      configue a limit port. (Default: 65535)
-t      Set the number of concurrent threads. (Default: 10)
-T      Set timeout in seconds. (Default: 5)

``` 

### IP (Required)

The IP address is mandatory for the scanner. It specifies the target to be scanned.

When only this argument is provided, the `Port Scanner` performs a full scan across ports 0 to 65535, displaying open ports, their associated services, and protocols.


### Advanced Options

```bash
    ## Threads | Default: 10
    ./main 127.0.0.1 -t 30
    
    ## Limit Port | Default : 65535
    ./main 127.0.0.1 -l 20000

    ## Start Port | Default: 0
    ./main 127.0.0.1 -s 1000

    ## Specified Port
    ./main 127.0.0.1 -p 631

    ## Set Timeout in sec | Default: 5 
    ./main 127.0.0.1 -T 10
``` 

### PORT

Used to test a specific port. With this option, the output indicates whether the specified port is open or closed.

Using the TCP/IP protocol, the socket attempts to establish a connection through the three-way handshake. A successful connection returns 0.

The script uses an `if` statement to check the return value. If the connection attempt returns 0, the output indicates that the port is open.

Using this option prevents the other scanning options from taking effect. For example:

⚠️ `./main 127.0.0.1 -p 80 -s 20 -l 100`

This will only display the result for port 80.

### START

Specifies the port at which the scan should begin, changing the `port` variable to the provided value.

Default: 0

### LIMIT

Specifies the upper limit of the scan, changing the `limit` variable to the provided value.

Default: 65535

### Threads

Specifies the number of workers operating in parallel, which increases execution speed.

Warning:
Using too many threads may overload your machine, lead to false positives, and result in being blocked by firewalls.

Default: 10

### Timeout

Sets the maximum time (in seconds) to wait for a response from a port before classifying it as filtered using non-blocking sockets and select().

Warning:
Setting a timeout that is too short may cause false negatives on slow or congested networks, while a very high value will significantly slow down the scan.

Default: 5

## Features

- Uses the `/etc/services` file to map port numbers to their corresponding services.
- Modularized code using `functions.h` and `functions.c`.



## 🚀 Usage

**1. Compile using `gcc`:**

```bash
gcc main.c functions.c -o main -lpthread
```

**2. Run the programm:**

```bash
./main 127.0.0.1
```


## ⚠️ Warning

- Developed for educational purposes.
- Do not use against systems without proper authorization.
- The script may produce false positives when identifying the services running on open ports.

## Author

d4vidlinux