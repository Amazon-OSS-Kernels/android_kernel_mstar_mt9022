#!/usr/bin/python

import sys
from array import array
from argparse import ArgumentParser
from Crypto.Signature import PKCS1_v1_5
from Crypto.Hash import SHA256
from Crypto.Hash import SHA384
from Crypto.PublicKey import RSA

SIGBYTE = ".bin.sig"
SIGBIN = ".bin.sig.bin"
HASH_DAT = "hash.bin"

h = lambda x: ' '.join(['%02x' % ord(i) for i in x])

parser = ArgumentParser()
parser.add_argument("pos1_hash_bin", help="input hash data")
parser.add_argument("pos2_privkey", help="input rsa private key")
parser.add_argument("-rsa", "--rsa=", help="RSA Algorithm", dest="rsaalgo", default="2048", type=int)
parser.add_argument("-sha", "--sha=", help="SHA Algorithm", dest="shaalgo", default="384", type=int)

def Txt2Key(keyFile):
    f = open(keyFile, 'rb')

    if '.pem' in keyFile:
        keyRSA = RSA.importKey(f.read())
    else:
        keyLine = f.readlines()
        keyElement = []
        for line in keyLine:
            line = line.strip('\r\n')
            line = line.strip('\n')
            keyElement.append(long(line.split(' = ')[1], 16))
        if len(keyElement) > 2: #private key
            keyRSA = RSA.construct( (keyElement[0], keyElement[1], keyElement[2], keyElement[3], keyElement[4]) )
        else: #public key
            keyRSA = RSA.construct( (keyElement[0], keyElement[1]) )

    return keyRSA

def main(argv):
    # read args
    args = parser.parse_args()

    hash_name = args.pos1_hash_bin.rsplit('.', 1)
    SIG = hash_name[0] + SIGBYTE
    SIGHEX = hash_name[0] + SIGBIN

    hash_bin = open(args.pos1_hash_bin, 'rb').read()

    # read RSA key
    key = Txt2Key(args.pos2_privkey)

    # sign encrypted keybank
    signer = PKCS1_v1_5.new(key)
    if args.shaalgo == 256:
        h = SHA256.new(hash_bin)
    elif args.shaalgo == 384:
        h = SHA384.new(hash_bin)
    signature = signer.sign(h)

    print 'args.shaalgo: %s' % args.shaalgo
    print h.hexdigest()

    print 'hash size: %s' % len(hash_bin)

    with open(HASH_DAT, 'wb') as fp:
        fp.write(h.digest())
        print "Generate %s" % HASH_DAT
    fp.close()

    print 'sig size: %s' % len(signature)

    signature_hex = " ".join("{:02x}".format(ord(c))for c in signature)
    with open(SIG, 'wb') as fp:
        count = 0
        for i in range(len(signature_hex)):
            fp.write(signature_hex[i])
            if(signature_hex[i] == ' '):
                count=count+1
                if((count%16) == 0):
                    fp.write('\r\n')
        print "Generate %s" % SIG
    fp.close()

    with open(SIGHEX, 'wb') as fp:
        fp.write(signature)
        print "Generate %s" % SIGHEX
    fp.close()

if __name__ == "__main__":
    main(sys.argv)

