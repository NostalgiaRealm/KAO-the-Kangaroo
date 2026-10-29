/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402626 thunk_FUN_0041ab90
 * Signature and identifiers may be inferred. Body: 00402626-0040262a
 * Decompiler message: 
 */

void thunk_FUN_0041ab90(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  bool bVar4;
  undefined1 auStack_20 [32];
  
  iVar1 = FUN_004c0fb0(&DAT_0055a888,&DAT_004cf11c,4);
  bVar4 = iVar1 == 0;
  (*DAT_005ccda8)(0x10,1);
  uVar2 = DAT_00557d3c - DAT_00523654 >> 2;
  if (DAT_00523600 <= uVar2) {
    uVar2 = 0;
  }
  uVar3 = thunk_FUN_00454550(&DAT_005235f8,uVar2);
  thunk_FUN_004938b0(0,10,0x40,0x40,0xffffffff,uVar3,0,0,0x3f800000,0x3f800000);
  FUN_004b364e(auStack_20,&DAT_004cf118,DAT_0056600c);
  (*DAT_005ccda8)(5,2);
  thunk_FUN_00457bf0(auStack_20,0x32,0x19,0x3f0ccccd,0x3f0ccccd,1,0xffffffff,1,0,0);
  (*DAT_005ccda8)(5,0);
  if (!bVar4) {
    thunk_FUN_004938b0(300,0x19a,0x40,0x40,0xffffffff,DAT_0052336c,0,bVar4,0x3f800000,0x3f800000);
    FUN_004b364e(auStack_20,&DAT_004cf118,DAT_004daad8);
    (*DAT_005ccda8)(5,2);
    thunk_FUN_00457bf0(auStack_20,0x162,0x1b0,0x3f0ccccd,0x3f0ccccd,1,0xffffffff,1,0,bVar4);
    (*DAT_005ccda8)(5,0);
  }
  uVar3 = thunk_FUN_00454550(&DAT_00523608,DAT_00557d3c >> 2);
  thunk_FUN_004938b0(400,0x1aa,0x2a,0x2a,0xffffffff,uVar3,0,0,0x3f800000,0x3f800000);
  FUN_004b364e(auStack_20,&DAT_004cf118,DAT_00566080);
  (*DAT_005ccda8)(5,2);
  thunk_FUN_00457bf0(auStack_20,0x1b8,0x1b0,0x3f0ccccd,0x3f0ccccd,1,0xffffffff,1,0,0);
  (*DAT_005ccda8)(5,0);
  if (!bVar4) {
    thunk_FUN_004938b0(0x208,0x19a,0x40,0x40,0xffffffff,DAT_005231dc,0,0,0x3f800000,0x3f800000);
    FUN_004b364e(auStack_20,&DAT_004cf118,DAT_00566b74);
    (*DAT_005ccda8)(5,2);
    thunk_FUN_00457bf0(auStack_20,0x248,0x1b0,0x3f0ccccd,0x3f0ccccd,1,0xffffffff,1,0,0);
    (*DAT_005ccda8)(5,0);
  }
  (*DAT_005ccda8)(0x10,0);
  return;
}

