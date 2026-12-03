# SocketForwarder
A TCP/UDP socket forwarder that can be configured to handle and forward messages from each of the configured group's senders to all configured receiver sockets in the group.

Please review the [Wiki](https://github.com/Kilemonn/SocketForwarder/wiki) for more specific argument and configuration information.

## Quick Start

### From Docker Image

Image available at: https://hub.docker.com/r/kilemon/socket-forwarder (**Make sure you `EXPOSE` the required ports that you wish to use as listener ports. By default the image exposes no ports.**)

The application container is configured via environment variables to setup the appropriate forwarder groups.
An example quickstart is outlined below, it creates the following configuration:

- TCP group with name `tcp-group-1`, which listens for new senders on port `11111` and new receivers on port `11112`.
- TCP group with name `tcp-group-2`, which listens for new senders on port `11113` and new receivers on port `11114`.
- UDP group with name `udp-group-1`, which listens for new senders on port `22222` and new receivers on port `22223`.
- UDP group with name `udp-group-2`, which listens for new senders on port `22224` and new receivers on port `22225`.
- It also configures the internal sockets to bind to the `ipv6` interface.

E.g. Docker compose:

```
services:
  forwarder:
    image: kilemon/socket-forwarder:latest
    environment:
      - socketforwarder.tcp.group.tcp-group-1.sender.port=11111
      - socketforwarder.tcp.group.tcp-group-1.receiver.port=11112
      - socketforwarder.tcp.group.tcp-group-2.sender.port=11113
      - socketforwarder.tcp.group.tcp-group-2.receiver.port=11114
      - socketforwarder.udp.group.udp-group-1.sender.port=22222
      - socketforwarder.udp.group.udp-group-1.receiver.port=22223
      - socketforwarder.udp.group.udp-group-2.sender.port=22224
      - socketforwarder.udp.group.udp-group-2.receiver.port=22225
      - socketforwarder.ip_version=ipv6
```
