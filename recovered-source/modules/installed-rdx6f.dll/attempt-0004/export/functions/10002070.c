/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002070 FUN_10002070
 * Signature and identifiers may be inferred. Body: 10002070-100020c4
 * Decompiler message: 
 */

uint __cdecl FUN_10002070(uint param_1,uint param_2,uint param_3)

{
  return (param_3 >> (8U - (char)DAT_10025ce4 & 0x1f)) << ((byte)DAT_10025cd8 & 0x1f) |
         (param_2 >> (8U - (char)DAT_10025ce0 & 0x1f)) << ((byte)DAT_10025cd4 & 0x1f) |
         (param_1 >> (8U - (char)DAT_10025cdc & 0x1f)) << ((byte)DAT_10025cd0 & 0x1f);
}

