/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c2a thunk_FUN_00496410
 * Signature and identifiers may be inferred. Body: 00402c2a-00402c2e
 * Decompiler message: 
 */

int thunk_FUN_00496410(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  if (DAT_005c8be8 == 8) {
    thunk_FUN_0042ec60(s_pm_LoadMesh____Too_many_meshes__004de8e0);
  }
  iVar2 = DAT_005c8be8 * 0xc0;
  thunk_FUN_0040fb60(&DAT_005b45d8 + iVar2,param_1,0,0);
  uVar1 = thunk_FUN_00494050(param_2);
  *(undefined4 *)(&DAT_005b4604 + iVar2) = uVar1;
  uVar1 = thunk_FUN_00494020(uVar1);
  *(undefined4 *)(&DAT_005b4600 + iVar2) = uVar1;
  iVar2 = DAT_005c8be8;
  DAT_005c8be8 = DAT_005c8be8 + 1;
  return iVar2;
}

