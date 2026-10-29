/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ae6 thunk_FUN_0046dda0
 * Signature and identifiers may be inferred. Body: 00401ae6-00401aea
 * Decompiler message: 
 */

void thunk_FUN_0046dda0(ushort *param_1,int param_2,int param_3)

{
  int iVar1;
  ushort uVar2;
  int iVar3;
  byte bVar4;
  byte bVar5;
  undefined4 uVar6;
  
  if (DAT_0057d504 != 0) {
    (*DAT_005ccda8)(3,*param_1);
    bVar4 = (byte)param_1[1] >> 1;
    bVar5 = bVar4 & 3;
    if ((bVar4 & 3) == 0) {
      bVar5 = -(param_2 != 0xff) & 2;
    }
    (*DAT_005ccda8)(5,bVar5);
    (*DAT_005ccda8)(4,2 - (uint)((param_1[1] & 1) != 0 || param_3 != 0));
    return;
  }
  uVar2 = *param_1;
  if ((uVar2 & 0x8000) == 0) {
    iVar1 = DAT_00635728 + (uint)uVar2 * 0x24;
    iVar3 = *(int *)(DAT_00635728 + 0x14 + (uint)uVar2 * 0x24);
    if (-1 < iVar3) {
      thunk_FUN_00494c90(iVar3);
    }
    if ((*(byte *)(iVar1 + 0xe) & 1) == 0) {
      uVar6 = *(undefined4 *)(iVar1 + 0x10);
    }
    else {
      uVar6 = thunk_FUN_00454550(iVar1 + 0x18,DAT_00557d3c >> 2);
    }
    (*DAT_005ccda8)(3,uVar6);
    bVar4 = (byte)param_1[1] >> 1;
    bVar5 = bVar4 & 3;
    if ((bVar4 & 3) == 0) {
      bVar5 = -(param_2 != 0xff) & 2;
    }
    (*DAT_005ccda8)(5,bVar5);
  }
  else {
    (*DAT_005ccda8)(3,0);
    (*DAT_005ccda8)(5,0);
  }
  (*DAT_005ccda8)(4,(-(uint)((param_1[1] & 1) != 0 || param_3 != 0) & 0xfffffffe) + 3);
  return;
}

