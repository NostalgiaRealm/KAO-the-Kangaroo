/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401da7 thunk_FUN_00415d70
 * Signature and identifiers may be inferred. Body: 00401da7-00401dab
 * Decompiler message: 
 */

undefined4 thunk_FUN_00415d70(int *param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  char cVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  uint uVar7;
  uint uStack_c8;
  undefined1 auStack_c0 [64];
  undefined1 auStack_80 [64];
  undefined1 auStack_40 [64];
  
  thunk_FUN_0042dc50(auStack_c0,param_2);
  thunk_FUN_0042cbd0(auStack_80,&DAT_004cde7c,auStack_c0);
  if (param_1[5] != 0) {
    thunk_FUN_00494e60(param_1[5],param_1[4],auStack_80,*param_1);
  }
  if (param_1[6] != 0) {
    iVar2 = thunk_FUN_004a5a20(param_1 + 0x18,auStack_c0);
    if (iVar2 == 0) {
      return 0;
    }
    thunk_FUN_0042cbd0(auStack_40,auStack_80,&DAT_0057d728);
    thunk_FUN_00494f00(param_1[6],param_1[4],auStack_40,*param_1);
    iVar2 = 0;
    if (0 < *param_1) {
      puVar5 = (undefined4 *)(param_1[6] + 0x1c);
      do {
        *puVar5 = param_4;
        puVar5 = puVar5 + 8;
        iVar2 = iVar2 + 1;
      } while (iVar2 < *param_1);
    }
    uVar6 = 3;
    bVar1 = (byte)((uint)param_4 >> 0x18);
    *(byte *)((int)param_1 + 0xa7) = bVar1;
    if ((char)param_1[0x2a] == -1) {
      uStack_c8 = 3;
      (*DAT_005ccda8)(3,param_1[0xb]);
      if (bVar1 != 0xff) {
        uStack_c8 = 2;
        uVar6 = 2;
      }
      if ((DAT_004dfa41 != '\x01') && (DAT_004dfa41 != '\x02')) {
        thunk_FUN_00414bd0(param_1,param_3,bVar1,uVar6);
        return 1;
      }
      uVar7 = param_1[0x28] & 1;
      if (DAT_004dfa41 == '\x02') {
        (*DAT_005ccda8)(3,0);
      }
      if (uVar7 == 0) {
        cVar4 = (param_3 != 0) + '\x02';
      }
      else {
        cVar4 = '\x01';
      }
      (*DAT_005ccda8)(4,cVar4);
      uVar6 = FUN_004142f0(param_1,param_1[0x17],param_1[0x14],bVar1,param_3,uVar7,uVar6);
      if (uVar7 == 0) {
        (*DAT_005ccda8)(4,1);
      }
      FUN_004142f0(param_1,uVar6,param_1[0x15],bVar1,0,1,uStack_c8);
      return 1;
    }
    (*DAT_005ccda8)(3,param_1[10]);
    if (bVar1 != 0xff) {
      uVar6 = 2;
    }
    if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
      uVar7 = param_1[0x28] & 1;
      if (DAT_004dfa41 == '\x02') {
        (*DAT_005ccda8)(3,0);
      }
      if (uVar7 == 0) {
        cVar4 = (param_3 != 0) + '\x02';
      }
      else {
        cVar4 = '\x01';
      }
      (*DAT_005ccda8)(4,cVar4);
      uVar3 = FUN_004142f0(param_1,param_1[0x17],param_1[0x14],bVar1,param_3,uVar7,uVar6);
      if (uVar7 == 0) {
        (*DAT_005ccda8)(4,1);
      }
      FUN_004142f0(param_1,uVar3,param_1[0x15],bVar1,0,1,uVar6);
    }
    else {
      thunk_FUN_00414bd0(param_1,param_3,bVar1,uVar6);
    }
    if ((char)param_1[0x2a] != '\0') {
      (*DAT_005ccda8)(5,2);
      uVar7 = ((uint)*(byte *)(param_1 + 0x2a) * (uint)bVar1) / 0xff;
      uVar6 = 3;
      uStack_c8 = uVar7 & 0xff;
      (*DAT_005ccda8)(3,param_1[0xb]);
      if ((char)uVar7 != -1) {
        uVar6 = 2;
      }
      if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
        thunk_FUN_00414840(param_1,param_3,uStack_c8,uVar6);
      }
      else {
        thunk_FUN_00414bd0(param_1,param_3,uStack_c8,uVar6);
      }
      (*DAT_005ccda8)(5,0);
    }
  }
  return 1;
}

