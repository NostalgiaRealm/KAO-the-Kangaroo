/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100075a2 entry
 * Signature and identifiers may be inferred. Body: 100075a2-1000763e
 * Decompiler message: 
 */

int entry(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = param_2;
  iVar2 = DAT_100deb4c;
  if (param_2 != 0) {
    if ((param_2 != 1) && (param_2 != 2)) goto LAB_100075ea;
    if ((DAT_100e06b0 != (code *)0x0) &&
       (iVar2 = (*DAT_100e06b0)(param_1,param_2,param_3), iVar2 == 0)) {
      return 0;
    }
    iVar2 = FUN_100074c9(param_1,param_2);
  }
  if (iVar2 == 0) {
    return 0;
  }
LAB_100075ea:
  iVar2 = FUN_1000ab6a();
  if (param_2 == 1) {
    if (iVar2 != 0) {
      return iVar2;
    }
    FUN_100074c9(param_1,0);
  }
  if ((param_2 != 0) && (param_2 != 3)) {
    return iVar2;
  }
  iVar3 = FUN_100074c9(param_1,param_2);
  param_2 = iVar2;
  if (iVar3 == 0) {
    param_2 = 0;
  }
  if (param_2 != 0) {
    if (DAT_100e06b0 != (code *)0x0) {
      iVar2 = (*DAT_100e06b0)(param_1,iVar1,param_3);
      return iVar2;
    }
    return param_2;
  }
  return 0;
}

