/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0042a370 FUN_0042a370
 * Signature and identifiers may be inferred. Body: 0042a370-0042a4ee
 * Decompiler message: 
 */

void FUN_0042a370(undefined4 param_1,int param_2,int param_3,uint param_4,int param_5)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  float local_84;
  float local_7c;
  float local_78;
  float local_74;
  undefined1 local_70 [16];
  undefined1 local_60 [16];
  undefined1 local_50 [16];
  undefined1 local_40 [64];
  
  if (param_5 == 0) {
    iVar2 = 3;
    local_84 = (float)(param_4 & 7) * 0.125;
  }
  else {
    iVar2 = 2;
    local_84 = (float)(param_4 & 3) * 0.25;
  }
  uVar3 = (param_4 >> iVar2) % *(uint *)(param_2 + 4);
  uVar4 = ((param_4 >> iVar2) + 1) % *(uint *)(param_2 + 4);
  if ((param_5 == 0) && (uVar4 == 0)) {
    uVar4 = uVar3;
  }
  iVar1 = *(int *)(*(int *)(param_2 + 8) + param_3 * 4);
  iVar2 = iVar1 + uVar3 * 0x14;
  iVar1 = iVar1 + uVar4 * 0x14;
  thunk_FUN_004106c0(local_50,iVar2);
  thunk_FUN_004106c0(local_70,iVar1);
  thunk_FUN_00498400(local_60,local_50,local_70,local_84);
  local_7c = (*(float *)(iVar1 + 8) - *(float *)(iVar2 + 8)) * local_84 + *(float *)(iVar2 + 8);
  local_78 = (*(float *)(iVar1 + 0xc) - *(float *)(iVar2 + 0xc)) * local_84 +
             *(float *)(iVar2 + 0xc);
  local_74 = (*(float *)(iVar1 + 0x10) - *(float *)(iVar2 + 0x10)) * local_84 +
             *(float *)(iVar2 + 0x10);
  thunk_FUN_004980a0(local_40,local_60);
  if ((*(byte *)(iVar2 + 1) & 0x80) != 0) {
    thunk_FUN_0042cb50(local_40,local_40);
  }
  thunk_FUN_0042cef0(local_40,&local_7c);
  thunk_FUN_0042cbd0(local_40,local_40,&DAT_004cde7c);
  thunk_FUN_0042e030(param_1,local_40);
  thunk_FUN_0042d230(param_1,0x8000);
  thunk_FUN_0042ce10(param_1,0xbf800000);
  return;
}

