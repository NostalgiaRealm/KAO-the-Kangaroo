/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100048c0 thunk_FUN_10004ef0
 * Signature and identifiers may be inferred. Body: 100048c0-100048c4
 * Decompiler message: 
 */

void thunk_FUN_10004ef0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  iVar2 = (**(code **)(*DAT_100bed48 + 0x28))(DAT_100bed48);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(s_d3d_EndScene_error___s_1001e4f0,pcVar3);
  }
  return;
}

