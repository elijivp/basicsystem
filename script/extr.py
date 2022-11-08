#!/usr/bin/python

import os, sys
import argparse

args = sys.argv[1:]

parser = argparse.ArgumentParser(description='headers and sources extractor', prog='Extractor', prefix_chars='-+')
parser.add_argument('-H', action='store_false', help='turn off headers (.h .hpp)')
parser.add_argument('-C', action='store_false', help='turn off sources (.cpp .cxx .c)')
parser.add_argument('-I', action='store_false', help='turn off incs (.inc)')
parser.add_argument('+D', action='store_true', help='append directories')
parser.add_argument('-R', action='store_false', help='non-recursive')
parser.add_argument('-n', action='store_true', help='names only')
parser.add_argument('-p', action='store_true', help='basepath on')
parser.add_argument('-a', action='store_true', help='hidden on')
parser.add_argument('path', help='start directory', nargs='?', default='.')
nspace = parser.parse_args(args)
#print nspace

WALKDIRS=nspace.D
WALKHEADERS=nspace.H
WALKSOURCES=nspace.C
WALKINCS=nspace.I
RECURSIVE=nspace.R

DOBASEPATH=nspace.p
DONAMESONLY=nspace.n
DOHIDDEN=nspace.a

PATH=nspace.path

if not os.path.isdir(PATH):
	print PATH, 'is not a directory!'
	sys.exit(0)

if PATH.endswith('/') and PATH != '/':
	PATH = PATH[:-1]

rslt=[]

def visit(lambdacvt, dir, names):
	pdir = dir
#	print pdir
	if DOBASEPATH == False:
		if pdir.startswith(PATH):
			lp = len(PATH)
			if len(pdir) > lp and pdir[lp] == '/':
				pdir = pdir[lp+1:]
			else:
				pdir = pdir[lp:]
	
	if DONAMESONLY:
		pdir = ''
	else:
		if pdir != '':
			pdir += '/'

	if DOHIDDEN == False:
		hiddens = filter(lambda x: x.startswith('.'), names)
		for h in hiddens:
			names.remove(h)

	for name in names:
		full = dir+'/'+name
		full = lambdacvt(full)
				
		if os.path.isdir(full):
			if WALKDIRS:			
				rslt.append(pdir + name)
		else:
			passbase,ext = os.path.splitext(full)
			if ext in ['.cpp', '.cxx', '.c'] and WALKSOURCES or ext in ['.h', '.hpp'] and WALKHEADERS or ext in ['.inc'] and WALKINCS:
				rslt.append(pdir + name)

fnarg = lambda x:x
if RECURSIVE:
	os.path.walk(PATH, visit, fnarg)
else:
	visit(fnarg, PATH, os.listdir(PATH))

for r in rslt:
	print r
