# README - address_normalizer #

**IMPORTANT:**
YOU NEED TO REBUILD build/ with CMAKE; run these in order:
1. \
`cmake -S . -B build`\
2. \
`cmake --build build --target address_normalizer_test`

*Note: If you'd like to build lynxhack_spatial and address_normalizer_test just omit the `--target address_normalizer_test`

3. \
`./build/Debug/address_normalizer_test` 

*Note: This runs the address_normalizer_test on Windows, if you pull this repo on a different OS your file path may look slightly different.