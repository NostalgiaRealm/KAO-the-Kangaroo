/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048d3d0 FUN_0048d3d0
 * Signature and identifiers may be inferred. Body: 0048d3d0-0048d4b2
 * Decompiler message: 
 */

void __fastcall FUN_0048d3d0(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((uint)param_2 >> 0x10);
  if (*(int *)(param_3 + 0x50) != 0) {
    *(int *)(param_3 + 0x50) = *(int *)(param_3 + 0x50) + -1;
  }
  if (*(uint *)(param_3 + 0x50) < 0x19) {
    uVar1 = __ftol(param_3 + 0x1c,*(undefined2 *)(param_3 + 0x5c),0);
    thunk_FUN_0048cde0(*(undefined4 *)(*(int *)(param_3 + 0x14) + 0x54),uVar1);
    uVar2 = extraout_var;
  }
  if (*(int *)(param_3 + 0x58) != 0) {
    *(int *)(param_3 + 0x58) = *(int *)(param_3 + 0x58) + -1;
    uVar1 = __ftol(param_3 + 0x1c,CONCAT22(uVar2,*(undefined2 *)(param_3 + 0x5c)),0);
    thunk_FUN_0048cde0(*(undefined4 *)(*(int *)(param_3 + 0x14) + 0x54),uVar1);
    uVar2 = extraout_var_00;
  }
  if ((*(int *)(param_3 + 0xd4) != 0) && (0 < *(int *)(*(int *)(param_3 + 0xd4) + 0x6c))) {
    thunk_FUN_0048cde0(*(undefined4 *)(*(int *)(param_3 + 0x14) + 0x54),0,param_3 + 0x1c,
                       CONCAT22(uVar2,*(undefined2 *)(param_3 + 0x5c)),0);
  }
  if (*(int *)(param_3 + 0x50) == 0) {
    thunk_FUN_004790a0(param_3,1);
  }
  return;
}

