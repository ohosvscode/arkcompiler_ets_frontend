#!/usr/bin/python3

import re

from .common import *

linePatten = re.compile(r'^(\w[\w\s\*]*)\(\*(\w+)\)\((.*)\)\s*;$')
paramPatten= re.compile(r'^\s*(\w[\w\s\*]+[\s\*])(\w+)\s*$')

def parseStatement(statement):
    result = linePatten.findall(statement)
    if len(result) != 1:
        raise Exception('Failed to parse: %s' % statement)

    retType, name, paramString = result[0]

    params = []
    for item in paramString.split(','):
        result = paramPatten.findall(item)
        if len(result) != 1:
            raise Exception('Failed to parse: %s' % item)

        paramType, paramName = result[0]
        params.append((paramType.strip(), paramName.strip()))

    return retType.strip(), name.strip(), params

def parseDeclFile(filename):
    functions = {}

    with open(filename, 'r') as f:
        for l in f:
            l = l.strip()

            if l.startswith('/*'):
                readComments(l, f)
                continue

            if len(l) == 0 or l.startswith('//'):
                continue
            
            statement = readStatement(l, f)

            retType, funcName, params = parseStatement(statement)
            functions[funcName] = (retType, funcName, params)

    return functions