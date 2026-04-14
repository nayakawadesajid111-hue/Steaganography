/*
 *Nmae : Sajid Nayakawade.
 *Project Name : LSB Steganography.


 *Tecnhology used: C programming.


 *Concept
          1. Bitwise operators
          2. Structure.
          3. Pointer and functions.
          4. Strings.
          5. Conditional construct.
          6. Dynamic memory allocation.
          7. Macros and User difined data type.
          8. File handling.

 *INPUTS:
          1. Encoding.
                 - Image file(.bmp)
                 - secret data file
          2. Decoding
                 - encryptd file.
 *STEPS
         > Validation of cla argument

           1.Encoding
                    1. Opening input files.
                    2. Checking file capacitty. Copying header data to output image
                    3. reading data of source image(RGB) encoding string and integer based returned status
                    4. Enocde magic strig
                    5. Encode extention and size
                    6. Encode secret data size and data
                    7. Displayed operations status.

           2.Decoding
                    1.Open encrypted file
                    2.read data from encrypted file.
                    3.decoded magic string
                    4.decode extention size and extention
                    5.Decode secret data size and data
                    6.Displayed decoded data.



 */
