#!/usr/bin/python

import struct
import sys
import os

from fabric.api import run, local, abort, cd, sudo, env, put, get
import fabric.state
from fabric.contrib.console import confirm
from fabric.decorators import hosts

fabric.state.output['running'] = False
fabric.state.output['status'] = False
env.user = 'user'
env.password = 'wizard'
env.skip_bad_hosts = True

env.abort_on_prompts = True

def hff(fname='clscr_hosts/hostips', operation=1):
	f = open(fname, "r")
	try:
		for line in f:
			line = line[0:len(line)-1]
			if operation == 1:
				env.hosts.append(line)
			elif operation == 2:
				env.hosts.remove(line)
	finally:
		f.close()
	print env.hosts
	print len(env.hosts)
	
def wo():
	env.warn_only = True

def so():
	fabric.state.output['stdout'] = False

def check():
	run('[ -d "/root/.ssh" ] && echo "Loaded, mounted..." || echo "Loaded, unmounted!"')

def txqueuelen():
	run('ifconfig eth0 txqueuelen 5000')
	run('ifconfig ib0 txqueuelen 40000')

#def pubkey():
#	put('/root/.ssh/id_rsa.pub', '/root/.ssh/authorized_keys', mode=0600)

def dsakey():
	put('/root/.ssh/id_dsa.pub', '/root/.ssh/id_dsa.pub', mode=0600)

def slurmkeygen():
	env.abort_on_prompts = False
	run('openssl genrsa -out /home/user/slurm/openssl.key')
	run('openssl rsa -in /home/user/slurm/openssl.key -pubout -out /home/user/slurm/openssl.cert')

def keygen():
	env.abort_on_prompts = False
	run('mkdir -p /root/.ssh/keys')
	run('ssh-keygen -t rsa -f /root/.ssh/keys/ssh_host_rsa_key')
	run('ssh-keygen -t dsa -f /root/.ssh/keys/ssh_host_dsa_key')
	run('ssh-keygen -t rsa1 -f /root/.ssh/keys/ssh_host_key')

def iscsigen():
	initiator = "## DO NOT EDIT OR REMOVE THIS FILE!\n"\
			"## If you remove this file, the iSCSI daemon will not start.\n"\
			"## If you change the InitiatorName, existing access control lists\n"\
			"## may reject this initiator.  The InitiatorName must be unique\n"\
			"## for each iSCSI initiator.  Do NOT duplicate iSCSI InitiatorNames.\n"\
			"InitiatorName=iqn.1993-08.org.debian:01:b9c35cb00"

	i0, i1, i2, i3 = env.host.split('.')
	initiator = initiator + i3.zfill(3)
	run('echo "' + initiator + '" > /root/initiatorname.iscsi')
	#run('ssh-keygen -t dsa -f /root/.ssh/keys/ssh_host_dsa_key')
	#run('ssh-keygen -t rsa1 -f /root/.ssh/keys/ssh_host_key')

#def getpubs():
#	run('ssh-keygen -t rsa')
#	locname =  '/root/.ssh/temp_id_rsa.pub'
#	get('/root/.ssh/id_rsa.pub', locname)
#	local('cat ' + locname + ' >> authorized_keys')
#	local('rm ' + locname)
def getpubkey():
	run('ssh-keygen -t rsa -f temprsa -N ""')
	get('temprsa.pub', 'temprsa.pub')
	local('cat temprsa.pub >> ~/.ssh/authorized_keys2')
	local('rm temprsa.pub')
	run('rm temprsa && rm temprsa.pub')
	
def setpubkey():
	local('ssh-keygen -t rsa -f temprsa -N ""')
	put('temprsa.pub', 'temprsa.pub')
	run('cat temprsa.pub >> ~/.ssh/authorized_keys')
	run('rm temprsa.pub')
	local('rm temprsa && rm temprsa.pub')
	

def sharefile(fname, outfname=''):
	if outfname == '':
		put(fname, fname)
	else:
		put(fname, outfname)

def ssharefile(fname, outfname=''):
	put(fname, '~/.fabtmpfile')
	if outfname == '':
		sudo('mv ~/.fabtmpfile ' + fname)
	else:
		sudo('mv ~/.fabtmpfile ' + outfname)


def su(cmd):
	sudo(cmd)

def netsettings():
	#run('ethtool -C ib0 rx-usecs-low 40 rx-usecs-high 1000 tx-usecs-low 40 tx-usecs-high 1000')
	#run('ethtool -C ib0 adaptive-rx off rx-usecs 5 rx-frames 2 tx-usecs 5 tx-frames 2')
	run('ethtool -G ib0 rx 8192 tx 8192')
	run('tc qdisc add dev ib0 root handle 1: pfifo_fast')
	run('ifconfig ib0 txqueuelen 4000')

def netsettings2():
	run('ethtool -C ib0 rx-usecs-low 40 rx-usecs-high 1000 tx-usecs-low 40 tx-usecs-high 1000')
	run('ethtool -C ib0 adaptive-rx off rx-usecs 5 rx-frames 2 tx-usecs 5 tx-frames 2')
	
#def getkey():
#	get('/root/.ssh/id_rsa.pub', '/root/
	

def __pure__(fname):
	f = open(fname, "r")
	try:
		for line in f:
			mac, ip = line.split(' ')
	finally:
		f.close()
		
def mnt():
#	str = run("mount | grep iscsi | cut -d '(' -f 2 | cut -d ',' -f 1")
	fso = fabric.state.output['stdout']
	fabric.state.output['stdout'] = False
	
	str = run("mount | grep iscsi || true")
	if str == None:
		print "FAILURE"
	else:
		devs = str.split("\n")
		devset = {'ro':[], 'rw':[], 'unk':[]}
		for line in devs:
			#print "line = " + line
			iscsi = line.split("iscsi/")
			if len(iscsi) > 1:
				id = iscsi[1].split("type")[0]
				rwo = line.split("(")[1].split(",")[0]
				if rwo in devset:
					devset[rwo].append(id)
				else:
					devset['unk'].append(id)
		
		result = ""
		for d in devset:
			if len(devset[d]) > 0:
				result = result + d + ": "
				devlist = devset[d]
				devlist.sort()
				for l in devlist:
					result = result + l
		print env.host,": ",result
	fabric.state.output['stdout'] = fso

#		s1 = str.split("iscsi/")[1]

def mount():
	devices = {'hdd': 2, 'ssd':6}
	for d in devices:
		count = devices[d]
		for i in xrange(1, count+1):
			dev = d + str(i)
			cmd = 'mount /mnt/iscsi/' + dev
			run(cmd)
	#run()	
		

def get1g(fname='iplist.txt', rname='clscr_hosts/hostips'):
	f = open(fname, "r")
	of = open(rname, "w")
	try:
		for line in f:
			mac, ip = line.split(' ')
			of.write(ip)
	finally:
		f.close()
		of.close()

def get40g(fname='iplist.txt', rname='clscr_hosts/mpd.hosts'):
	f = open(fname, "r")
	of = open(rname, "w")
	try:
		for line in f:
#			line = line[0:len(line)-1]
			mac, ip = line.split(' ')
			i0, i1, i2, i3 = ip.split('.')
			ip40 = '192.168.100.' + i3
			of.write(ip40)
	finally:
		f.close()
		of.close()

def getdhcp(fname='iplist.txt'):
	d0 = open("clscr_dhcp/dhcpdbase", "r")
	d = open("clscr_dhcp/dhcpd.conf", "w")
	d.write(d0.read(8192))
	d0.close()
	f = open(fname, "r")
	try:
		i = 1
		for line in f:
			line = line[0:len(line)-1]
			mac, ip = line.split(' ')
			mac = mac[3:len(mac)]
			mac = mac.replace('-', ':')
			i0, i1, i2, i3 = ip.split('.')
			d.write('host blade1-'+str(i)+'{\n    hardware ethernet ' + mac + ';\n    fixed-address ' + ip + ';\n}\n')
			i += 1
	finally:
		f.close()
		d.close()

#tr -d "\r" < /pxe-boot1/opt/slurm/etc/slurm.conf > /pxe-boot1/opt/slurm/etc/slurm.conf_tr

def getslurm(fname='iplist.txt'):
	d0 = open("clscr_slurm/slurmbase", "r")
	d = open("clscr_slurm/slurm.conf", "w")
	d.write(d0.read(8192*4))
	d0.close()
	f = open(fname, "r")
	strnodes = ''
	try:
		i = 1
		for line in f:
			line = line[0:len(line)-1]
			mac, ip = line.split(' ')
			i0, i1, i2, i3 = ip.split('.')
			d.write('NodeName=blade1-'+str(i3)+' NodeAddr=192.168.100.'+str(i3)+' RealMemory=60000 Sockets=2 CoresPerSocket=8 ThreadsPerCore=1\n')
			strnodes = strnodes + 'blade1-'+str(i3)+','
	finally:
		f.close()
		d.write('PartitionName=debug Nodes='+strnodes[0:len(strnodes)-1]+' Default=YES MaxTime=INFINITE State=UP')
		d.close()

def gethosts(fname='iplist.txt'):
	d = open("clscr_hosts/hosts", "w")
	f = open(fname, "r")
	try:
		d.write('127.0.0.1	localhost\n')	
#		d.write('192.168.55.13	blade1-1\n')
#		d.write('192.168.100.13	blade1-1\n')
		for line in f:
			line = line[0:len(line)-1]
			mac, ip = line.split(' ')
			i0, i1, i2, i3 = ip.split('.')
#			d.write('192.168.55.'+i3+'	blade1-'+i3+'\n')
			d.write('192.168.100.'+i3+'	blade1-'+i3+'\n')
	finally:
		f.close()
		d.close()
	

def getpxe(fname='iplist.txt'):
	p0 = open("clscr_pxelinux/pxelinuxbase", "r")
	pxebase = p0.read(8192)
	pxebase0,pxebase1,pxebase2 = pxebase.split('?')
	p0.close()
	f = open(fname, "r")
	try:
		for line in f:
			line = line[0:len(line)-1]
			mac, ip = line.split(' ')
			p = open("clscr_pxelinux/pxelinux.cfg/" + mac, "w")
			i0, i1, i2, i3 = ip.split('.')	
			hostname = 'blade1-'+i3
			p.write(pxebase0)
			p.write(ip)
			p.write(pxebase1)
			p.write(hostname)
			p.write(pxebase2)
			p.close()
	finally:
		f.close()
		
		
def show(fname='iplist.txt'):
	f = open(fname, "r")
	try:
		for line in f:
			line = line[0:len(line)-1]
			mac, ip = line.split(' ')
			print "mac: " + mac + ", ip: " + ip
	finally:
		f.close()
		
def update(fname='iplist.txt'):
	get1g(fname)
	get40g(fname)
	getdhcp(fname)
	getpxe(fname)
	gethosts(fname)
	getslurm(fname)

def nport(port, fname, hosts):
	local("nmap -p" + str(port) + " -iL " + hosts + " --open -oG ." + fname + " > /dev/null")
	local("tail -n +2 ." + fname + " | grep open | cut -d '(' -f 1 | cut -d ' ' -f 2 > " + fname)
	local("rm ." + fname)

def alive(hosts='clscr_hosts/hostips', operation=1):
	nport(22, "alive.txt", hosts)
	hff("alive.txt", operation)
	
def list(hosts='clscr_hosts/hostips'):
	hff(hosts, 1)

def slurmive(hosts='clscr_hosts/hostips', operation=1):
	nport(6818, "slurmive.txt", hosts)
	hff("slurmive.txt", operation)
	#local("cat " + fname + " | wc -l")

def exclude(src1, src2):
	globals()[src1](operation=1)
	globals()[src2](operation=2)

def excl():
	print "wow"

def etoi(ifname, ofname):
	fin = open(ifname, "r")
	fout = open(ofname, "w")
	try:
		for line in fin:
			line = line[0:len(line)-1]
			ip1,ip2,ip3,ip4 = line.split('.')
			fout.write(ip1 + "." + ip2 + ".100." + ip4 + "\n")
	finally:
		fin.close()
		fout.close()


def checkshare():
	run('ls -la /share')

#def udptest():
#	run('netperf -t UDP_STREAM -H')
def freq():
	run('cat /sys/devices/system/cpu/cpu*/cpufreq/cpuinfo_cur_freq')


def ntpup():
	sudo('ntpdate -u 10.10.1.1')


def collect(filename, outfolder=None):
	if 'outfolder' not in env:
		if outfolder is not None:
			local('mkdir -p ' + outfolder)
			env['outfolder'] = outfolder + "/"
		else:
			env['outfolder'] = ""
	resultpath = os.path.normpath(env.outfolder + os.path.split(filename)[1] + '_' + env.host)
	print resultpath
	get(filename, resultpath)
