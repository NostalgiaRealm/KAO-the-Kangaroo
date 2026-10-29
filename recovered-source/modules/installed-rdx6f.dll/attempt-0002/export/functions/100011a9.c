/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011a9 thunk_FUN_10003390
 * Signature and identifiers may be inferred. Body: 100011a9-100011ad
 * Decompiler message: 
 */

int __cdecl thunk_FUN_10003390(int param_1)

{
  uint uVar1;
  
  uVar1 = *(uint *)(&DAT_10025ec8 + param_1 * 0x2fc4);
  if ((uVar1 & 1) != 0) {
    return 0x10;
  }
  if ((uVar1 & 2) != 0) {
    return 0x18;
  }
  return (uVar1 & 4) << 3;
}

