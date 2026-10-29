/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010394 FUN_10010394
 * Signature and identifiers may be inferred. Body: 10010394-100103f9
 * Decompiler message: 
 */

void __cdecl FUN_10010394(byte *param_1)

{
  int iVar1;
  undefined *extraout_ECX;
  undefined4 uVar2;
  undefined *this;
  byte local_c [8];
  
  if (((param_1 == (byte *)0x0) || (*param_1 == 0)) ||
     (iVar1 = _strcmp((char *)param_1,"ACP"), iVar1 == 0)) {
    uVar2 = 0x1004;
  }
  else {
    this = &DAT_1001a490;
    iVar1 = _strcmp((char *)param_1,"OCP");
    if (iVar1 != 0) goto LAB_100103f0;
    uVar2 = 0xb;
  }
  iVar1 = (*DAT_100deddc)(DAT_100dedd8,uVar2,local_c,8);
  if (iVar1 == 0) {
    return;
  }
  param_1 = local_c;
  this = extraout_ECX;
LAB_100103f0:
  FUN_10011c21(this,param_1);
  return;
}

