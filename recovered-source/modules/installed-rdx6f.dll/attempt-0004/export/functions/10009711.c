/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009711 gap_routine_10009711
 * Signature and identifiers may be inferred. Body: 10009711-1000972c
 * Decompiler message: 
 */

undefined4 gap_routine_10009711(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 + 0xfU & 0xfffffff0;
  if (uVar1 < 0x781) {
    DAT_10020904 = uVar1;
    return 1;
  }
  return 0;
}

