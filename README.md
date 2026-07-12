# A really simple VXI-11 server.

Only responds to "*IDN?".
Writes terminated by EOI.

```sh
sudo apt-get install build-essential cmake libtirpc-dev rpcsvc-proto

git clone https://github.com/mdavidsaver/vxi11sim.git

cmake -S vxi11sim -B vxi11sim/build
cmake --build vxi11sim/build

./vxi11sim/build/vxi11sim
```

Concurrently:

```sh
sudo apt-get install python3-pyvisa ipython

ipython
```

Then enter:

```py
In [1]: import pyvisa

In [2]: rm = pyvisa.ResourceManager()

In [3]: I=rm.open_resource('TCPIP0::127.0.0.1::instr0::INSTR')

In [4]: I.write_termination=''

In [5]: I.write('*IDN?')
Out[5]: 5

In [6]: I.read()
Out[6]: 'vxi11sim,0.0'
```
