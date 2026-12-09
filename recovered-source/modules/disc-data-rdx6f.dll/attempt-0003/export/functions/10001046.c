/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001046 thunk_FUN_10004f00
 * Signature and identifiers may be inferred. Body: 10001046-1000104a
 * Decompiler message: 
 */

void thunk_FUN_10004f00(void)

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

