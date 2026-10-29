/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00422630 FUN_00422630
 * Signature and identifiers may be inferred. Body: 00422630-00422857
 * Decompiler message: 
 */

undefined4 FUN_00422630(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  if ((*(byte *)(param_1 + 0x18) & 0x40) == 0) {
    if (param_5 == 0) {
      uVar3 = *(ushort *)(param_1 + 0x10);
      uVar2 = *(ushort *)(param_1 + 0x12);
      uVar1 = *(ushort *)(param_1 + 0x14);
    }
    else {
      uVar1 = *(ushort *)(param_1 + 0x10);
      uVar2 = *(ushort *)(param_1 + 0x12);
      uVar3 = *(ushort *)(param_1 + 0x14);
    }
    iVar6 = (uint)uVar1 * 0x10 + param_6;
    iVar5 = (uint)uVar3 * 0x10 + param_6;
    param_6 = (uint)uVar2 * 0x10 + param_6;
    if ((((*(float *)(param_2 + param_3 * 4) - *(float *)(iVar5 + param_3 * 4)) *
          (*(float *)(iVar5 + param_4 * 4) - *(float *)(param_6 + param_4 * 4)) <
          (*(float *)(param_2 + param_4 * 4) - *(float *)(iVar5 + param_4 * 4)) *
          (*(float *)(iVar5 + param_3 * 4) - *(float *)(param_6 + param_3 * 4))) &&
        ((*(float *)(param_2 + param_3 * 4) - *(float *)(param_6 + param_3 * 4)) *
         (*(float *)(param_6 + param_4 * 4) - *(float *)(iVar6 + param_4 * 4)) <
         (*(float *)(param_2 + param_4 * 4) - *(float *)(param_6 + param_4 * 4)) *
         (*(float *)(param_6 + param_3 * 4) - *(float *)(iVar6 + param_3 * 4)))) &&
       ((*(float *)(iVar6 + param_4 * 4) - *(float *)(iVar5 + param_4 * 4)) *
        (*(float *)(param_2 + param_3 * 4) - *(float *)(iVar6 + param_3 * 4)) <
        (*(float *)(param_2 + param_4 * 4) - *(float *)(iVar6 + param_4 * 4)) *
        (*(float *)(iVar6 + param_3 * 4) - *(float *)(iVar5 + param_3 * 4)))) {
      return 1;
    }
  }
  else {
    if (param_5 == 0) {
      uVar4 = *(ushort *)(param_1 + 0x10);
      uVar3 = *(ushort *)(param_1 + 0x12);
      uVar2 = *(ushort *)(param_1 + 0x14);
      uVar1 = *(ushort *)(param_1 + 0x16);
    }
    else {
      uVar1 = *(ushort *)(param_1 + 0x10);
      uVar2 = *(ushort *)(param_1 + 0x12);
      uVar3 = *(ushort *)(param_1 + 0x14);
      uVar4 = *(ushort *)(param_1 + 0x16);
    }
    iVar7 = (uint)uVar2 * 0x10 + param_6;
    iVar6 = (uint)uVar3 * 0x10 + param_6;
    iVar5 = (uint)uVar1 * 0x10 + param_6;
    param_6 = (uint)uVar4 * 0x10 + param_6;
    if ((((*(float *)(param_2 + param_3 * 4) - *(float *)(param_6 + param_3 * 4)) *
          (*(float *)(param_6 + param_4 * 4) - *(float *)(iVar6 + param_4 * 4)) <
          (*(float *)(param_2 + param_4 * 4) - *(float *)(param_6 + param_4 * 4)) *
          (*(float *)(param_6 + param_3 * 4) - *(float *)(iVar6 + param_3 * 4))) &&
        ((*(float *)(param_2 + param_3 * 4) - *(float *)(iVar6 + param_3 * 4)) *
         (*(float *)(iVar6 + param_4 * 4) - *(float *)(iVar7 + param_4 * 4)) <
         (*(float *)(param_2 + param_4 * 4) - *(float *)(iVar6 + param_4 * 4)) *
         (*(float *)(iVar6 + param_3 * 4) - *(float *)(iVar7 + param_3 * 4)))) &&
       (((*(float *)(iVar7 + param_4 * 4) - *(float *)(iVar5 + param_4 * 4)) *
         (*(float *)(param_2 + param_3 * 4) - *(float *)(iVar7 + param_3 * 4)) <
         (*(float *)(param_2 + param_4 * 4) - *(float *)(iVar7 + param_4 * 4)) *
         (*(float *)(iVar7 + param_3 * 4) - *(float *)(iVar5 + param_3 * 4)) &&
        ((*(float *)(param_2 + param_3 * 4) - *(float *)(iVar5 + param_3 * 4)) *
         (*(float *)(iVar5 + param_4 * 4) - *(float *)(param_6 + param_4 * 4)) <
         (*(float *)(iVar5 + param_3 * 4) - *(float *)(param_6 + param_3 * 4)) *
         (*(float *)(param_2 + param_4 * 4) - *(float *)(iVar5 + param_4 * 4)))))) {
      return 1;
    }
  }
  return 0;
}

