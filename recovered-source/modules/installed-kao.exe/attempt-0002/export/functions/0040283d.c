/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040283d reviewed_ilt_target_0041dd50
 * Signature and identifiers may be inferred. Body: 0040283d-00402841
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0041dd50(undefined4 *param_1,undefined4 *param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uStack_40;
  float fStack_3c;
  undefined4 uStack_38;
  undefined1 auStack_34 [12];
  undefined1 auStack_28 [12];
  undefined1 auStack_1c [28];
  
  if (DAT_004daad0 < 1) {
    return 0;
  }
  uVar1 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  thunk_FUN_0043c540(*param_1,auStack_28,auStack_34,param_1[0xc],(uint)param_1[0xd] % uVar1);
  *param_2 = param_1[2];
  param_2[1] = param_1[3];
  param_2[2] = param_1[4];
  iVar2 = thunk_FUN_00444d60(param_2,auStack_1c,0,0);
  if (iVar2 == 0) {
    return 0;
  }
  fStack_3c = DAT_00578d28 + 16.0;
  uStack_40 = DAT_00578d24;
  uStack_38 = DAT_00578d2c;
  uVar3 = thunk_FUN_00407a60(auStack_28,auStack_34,param_2,&uStack_40,(float)param_1[9] + 180.0);
  return uVar3;
}

