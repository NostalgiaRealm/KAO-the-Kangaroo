/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437fc8 FUN_00437fc8
 * Signature and identifiers may be inferred. Body: 00437fc8-00438056
 * Decompiler message: 
 */

void FUN_00437fc8(int *param_1)

{
  HIMAGELIST p_Var1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_00438057;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  p_Var1 = ImageList_Create(param_1[10],param_1[9],
                            *(uint *)(&DAT_0047b810 + (uint)*(byte *)((int)param_1 + 0x35) * 4) |
                            0xfe,param_1[0xb],param_1[0xb]);
  param_1[0xc] = (int)p_Var1;
  if (p_Var1 == (HIMAGELIST)0x0) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047cc9c,(int *)&local_8);
    piVar2 = FUN_0040b074((int *)&DAT_0040e188,'\x01',local_8);
    FUN_0040359c(piVar2);
  }
  if (param_1[0xe] != 0x1fffffff) {
    FUN_00438530(param_1,param_1[0xe]);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0043805e;
  puStack_1c = (undefined1 *)0x438056;
  FUN_00403ae8((int *)&local_8);
  return;
}

