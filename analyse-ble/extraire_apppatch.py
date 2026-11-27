"""Extraire hors ligne l'AppPatch du binaire BLE 2.7.0_0015 analysé."""

import argparse
import hashlib
import lzma
from pathlib import Path
import struct


SOURCE_SHA256 = "061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7"
DECODED_SHA256 = "95edba0d2d4a46405bfbb1a433b7ad4c1c72fc1787bc76eefe99a727c711bbae"
PACKED_OFFSET = 0xA000
PACKED_HEADER_SIZE = 0x60
IMAGE_HEADER_SIZE = 0x400
MAX_BLOCK_SIZE = 0x4000
MORE_BLOCKS = 0xFFFDFF00
LAST_BLOCK = 0xFFFFFF00
BLOCK_HEADER = struct.Struct("<IHH")


def extract_app_patch(source: bytes) -> bytes:
    if hashlib.sha256(source).hexdigest() != SOURCE_SHA256:
        raise ValueError("Le SHA-256 ne correspond pas au fichier BLE étudié.")

    packed_size = int.from_bytes(source[PACKED_OFFSET + 8:PACKED_OFFSET + 12], "little")
    offset = PACKED_OFFSET + PACKED_HEADER_SIZE
    if len(source) - offset != packed_size:
        raise ValueError("Longueur de l'AppPatch compressé incohérente.")

    decoded = bytearray()
    while True:
        marker, decoded_size, compressed_size = BLOCK_HEADER.unpack_from(source, offset)
        offset += BLOCK_HEADER.size
        end = offset + compressed_size
        if marker not in (MORE_BLOCKS, LAST_BLOCK) or end > len(source):
            raise ValueError("Bloc compressé hors limites ou marqueur inconnu.")
        if not 0 < decoded_size <= MAX_BLOCK_SIZE:
            raise ValueError("Taille de bloc décompressé invalide.")

        decoder = lzma.LZMADecompressor(format=lzma.FORMAT_ALONE, memlimit=8 * 1024 * 1024)
        block = decoder.decompress(source[offset:end], max_length=decoded_size + 1)
        if len(block) != decoded_size or not decoder.eof or decoder.unused_data:
            raise ValueError("Flux LZMA incohérent avec le descripteur de bloc.")
        decoded.extend(block)
        offset = end
        if marker == LAST_BLOCK:
            break

    if source[offset:] != b"\xff" * 3:
        raise ValueError("Remplissage final inattendu.")
    payload_size = int.from_bytes(decoded[8:12], "little")
    if len(decoded) - IMAGE_HEADER_SIZE != payload_size:
        raise ValueError("Longueur de l'AppPatch décompressé incohérente.")
    if hashlib.sha256(decoded).hexdigest() != DECODED_SHA256:
        raise ValueError("Le SHA-256 de l'image décompressée diffère de la référence.")
    return bytes(decoded)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="Fichier BLE original")
    parser.add_argument("destination", type=Path, help="Nouveau fichier d'analyse")
    args = parser.parse_args()
    try:
        image = extract_app_patch(args.source.read_bytes())
        with args.destination.open("xb") as output:
            output.write(image)
    except (OSError, ValueError, lzma.LZMAError, struct.error) as error:
        parser.exit(1, f"{error}\n")
    print(f"{len(image)} octets, SHA-256 {DECODED_SHA256}")


if __name__ == "__main__":
    main()
