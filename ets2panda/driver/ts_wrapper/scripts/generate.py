#!/usr/bin/python3

import os
import sys

from internal.decl_parser   import parseDeclFile
from internal.generator     import generate
from internal.idl_parser    import parseIdlFile

def main():
    if len(sys.argv) <= 2:
        print('Need input folder and output folder')
        return

    idlFile = os.path.join(sys.argv[1], 'es2panda_lib.idl')
    declFile = os.path.join(sys.argv[1], 'es2panda_lib_decl.inc')

    if not os.access(idlFile, os.R_OK):
        raise Exception('%s cannot read' % idlFile)

    if not os.access(declFile, os.R_OK):
        raise Exception('%s cannot read' % declFile)

    typeDeclMap = parseIdlFile(idlFile)
    functions = parseDeclFile(declFile)
    generate(sys.argv[2], typeDeclMap, functions)

if __name__ == '__main__':
    main()
