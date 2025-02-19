#!/usr/bin/python3

import re

def trimLineComment(l):
    pos = l.find('//')
    if pos > 0:
        l = l[: pos].strip()

    return l

def readUntil(string, f, endWord, ignoreComment):
    if not ignoreComment:
        string = trimLineComment(string)

    if string.endswith(endWord):
        return string

    for l in f:
        l = l.strip()
        if not ignoreComment:
            l = trimLineComment(l)

        string += l
        if l.endswith(endWord):
            break

    return string

def readComments(comments, f):
    return readUntil(comments, f, '*/', True)

def readStatement(statement, f):
    return readUntil(statement, f, ';', False)

def makeInterfaceName(desc):
    items = [desc.getName()]

    for item in desc.getTemplates():
        items.append(makeInterfaceName(item))

    return '_'.join(items)

constructorPattern = re.compile(r'^(Create|Update)\d*$')

def makeCApiName(interfaceName, function):
    name = function.getName()
    if function.getIsStatic() and constructorPattern.match(name):
        return name[: 6] + interfaceName + name[6 :]
    else:
        return interfaceName + name

class OutputStream:
    def __init__(self):
        self.buffer = ''

    def __str__(self):
        return self.buffer

    def append(self, buf):
        if isinstance(buf, str):
            self.buffer += buf
        elif isinstance(buf, OutputStream):
            self.buffer += buf.buffer
        else:
            raise Exception('Unknown type of param')

    def getBuffer(self):
        return self.buffer

class SourceOutput:
    def __init__(self):
        self.bridge = OutputStream()
        self.bridgeDecl = OutputStream()
        self.ts = OutputStream()

    def tsStream(self):
        return self.ts

    def bridgeStream(self):
        return self.bridge

    def bridgeDeclStream(self):
        return self.bridgeDecl
