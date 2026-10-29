// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402bb2

int thunk_FUN_00496390(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  if (DAT_005c8be8 == 8) {
    thunk_FUN_0042ec60(s_pm_LoadMesh____Too_many_meshes__004de8e0);
  }
  iVar1 = DAT_005c8be8 * 0xc0;
  thunk_FUN_0040fb60(&DAT_005b45d8 + iVar1,param_1,param_2,param_3);
  *(undefined4 *)(&DAT_005b4604 + iVar1) = 0xffffffff;
  iVar1 = DAT_005c8be8;
  DAT_005c8be8 = DAT_005c8be8 + 1;
  return iVar1;
}


