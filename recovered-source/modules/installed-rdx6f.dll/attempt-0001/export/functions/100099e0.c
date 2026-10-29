/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100099e0 FUN_100099e0
 * Signature and identifiers may be inferred. Body: 100099e0-10009a24
 * Decompiler message: 
 */

void __cdecl FUN_100099e0(int param_1,int param_2,byte *param_3)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 + 0x18 + (param_2 - *(int *)(param_1 + 0x10) >> 0xc) * 8);
  *piVar1 = *piVar1 + (uint)*param_3;
  *param_3 = 0;
  piVar1[1] = 0xf1;
  if ((*piVar1 == 0xf0) && (DAT_100deb68 = DAT_100deb68 + 1, DAT_100deb68 == 0x20)) {
    FUN_100098c7(0x10);
  }
  return;
}

