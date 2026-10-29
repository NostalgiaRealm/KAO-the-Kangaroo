// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402e5a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0042a370(undefined4 param_1,int param_2,int param_3,uint param_4,int param_5)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  float fStack_84;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [64];
  
  if (param_5 == 0) {
    iVar2 = 3;
    fStack_84 = (float)(param_4 & 7) * _DAT_004c76ac;
  }
  else {
    iVar2 = 2;
    fStack_84 = (float)(param_4 & 3) * _DAT_004c736c;
  }
  uVar3 = (param_4 >> iVar2) % *(uint *)(param_2 + 4);
  uVar4 = ((param_4 >> iVar2) + 1) % *(uint *)(param_2 + 4);
  if ((param_5 == 0) && (uVar4 == 0)) {
    uVar4 = uVar3;
  }
  iVar1 = *(int *)(*(int *)(param_2 + 8) + param_3 * 4);
  iVar2 = iVar1 + uVar3 * 0x14;
  iVar1 = iVar1 + uVar4 * 0x14;
  thunk_FUN_004106c0(auStack_50,iVar2);
  thunk_FUN_004106c0(auStack_70,iVar1);
  thunk_FUN_00498400(auStack_60,auStack_50,auStack_70,fStack_84);
  fStack_7c = (*(float *)(iVar1 + 8) - *(float *)(iVar2 + 8)) * fStack_84 + *(float *)(iVar2 + 8);
  fStack_78 = (*(float *)(iVar1 + 0xc) - *(float *)(iVar2 + 0xc)) * fStack_84 +
              *(float *)(iVar2 + 0xc);
  fStack_74 = (*(float *)(iVar1 + 0x10) - *(float *)(iVar2 + 0x10)) * fStack_84 +
              *(float *)(iVar2 + 0x10);
  thunk_FUN_004980a0(auStack_40,auStack_60);
  if ((*(byte *)(iVar2 + 1) & 0x80) != 0) {
    thunk_FUN_0042cb50(auStack_40,auStack_40);
  }
  thunk_FUN_0042cef0(auStack_40,&fStack_7c);
  thunk_FUN_0042cbd0(auStack_40,auStack_40,&DAT_004cde7c);
  thunk_FUN_0042e030(param_1,auStack_40);
  thunk_FUN_0042d230(param_1,0x8000);
  thunk_FUN_0042ce10(param_1,0xbf800000);
  return;
}


