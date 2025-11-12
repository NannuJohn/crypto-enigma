# Crypto Wallet CODEC

A graphical application for encoding and decoding 12-word wallet seed phrases into hexadecimal strings.

## Building and Running

g++ -o WalletCodec WalletCodec.cpp -lfltk
./WalletCodec## Usage

### Encoding a Seed Phrase

1. Enter your secret seed word in the "Seed:" field (any word, case-sensitive)
2. Enter your 12 words in the "Word 1:" through "Word 12:" fields (must be from the BIP39 word list)
3. Click "Encode"
4. The 33-character hex string will appear in the "Hex:" field

### Decoding a Hex String

1. Enter the same secret seed word in the "Seed:" field
2. Enter the 33-character hex string in the "Hex:" field
3. Click "Decode"
4. The 12 decoded words will appear in the word fields

## Requirements

- **Seed Word**: Any word you choose (must be remembered for decoding)
- **12 Words**: Must be from the 2048-word BIP39 word list, case-sensitive
- **Hex String**: Exactly 33 hexadecimal characters (0-9, a-f, A-F)

⚠️ **Note**: Keep your seed word safe - you need it to decode the hex string.