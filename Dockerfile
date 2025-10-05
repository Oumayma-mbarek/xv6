FROM ubuntu:24.04

RUN apt-get update && apt-get install -y build-essential

ENTRYPOINT ["/bin/bash", "-c", "cd /xv6 && make xv6.img && make fs.img"]