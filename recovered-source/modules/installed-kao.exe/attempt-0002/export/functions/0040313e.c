/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040313e reviewed_ilt_target_00474d80
 * Signature and identifiers may be inferred. Body: 0040313e-00403142
 * Decompiler message: 
 */

uint __thiscall reviewed_ilt_target_00474d80(undefined4 param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  thunk_FUN_004991f0(param_1);
  iVar1 = __ftol();
  if (iVar1 == 0) {
    return (param_2 | 0xffffff00) << 8 | param_2;
  }
  if (iVar1 != 1) {
    if (iVar1 != 2) {
      thunk_FUN_004991f0();
      thunk_FUN_004991f0();
      thunk_FUN_004991f0();
      uVar2 = __ftol();
      uVar3 = __ftol();
      uVar4 = __ftol();
      return uVar4 | ((uVar2 | 0xffffff00) << 8 | uVar3) << 8;
    }
    thunk_FUN_004991f0(param_1);
    uVar2 = __ftol();
    return uVar2 | ((param_2 | 0xffffff00) << 8 | param_2) << 8;
  }
  thunk_FUN_004991f0(param_1);
  uVar2 = __ftol();
  return (uVar2 | (param_2 | 0xffffff00) << 8) << 8 | param_2;
}

