#!/bin/sh
setcap 'CAP_NET_RAW+eip CAP_NET_ADMIN=eip' $1
