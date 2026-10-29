/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467258 FUN_00467258
 * Signature and identifiers may be inferred. Body: 00467258-00467330
 * Decompiler message: 
 */

char FUN_00467258(int *param_1,int param_2)

{
  ushort uVar1;
  ushort *puVar2;
  ushort *puVar3;
  undefined4 uVar4;
  int iVar5;
  char cVar6;
  int *piStack_14;
  
  puVar2 = (ushort *)param_1[param_2 + 0x10];
  if (puVar2 == (ushort *)0x0) {
    iVar5 = *param_1;
    *(undefined4 *)(iVar5 + 0x14) = 0x33;
    *(int *)(iVar5 + 0x18) = param_2;
    (**(code **)*param_1)();
  }
  cVar6 = '\0';
  iVar5 = 0;
  puVar3 = puVar2;
  do {
    if (0xff < *puVar3) {
      cVar6 = '\x01';
    }
    iVar5 = iVar5 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar5 < 0x40);
  if (*(int *)(puVar2 + 0x40) == 0) {
    FUN_0046720c(param_1,0xdb);
    uVar4 = 0x83;
    if (cVar6 == '\0') {
      uVar4 = 0x43;
    }
    FUN_0046722c(param_1,uVar4);
    FUN_004671dc(param_1,cVar6 * '\x10' + (char)param_2);
    piStack_14 = &DAT_0047bf98;
    iVar5 = 0;
    do {
      uVar1 = puVar2[*piStack_14];
      if (cVar6 != '\0') {
        FUN_004671dc(param_1,(char)(uVar1 >> 8));
      }
      FUN_004671dc(param_1,(char)uVar1);
      iVar5 = iVar5 + 1;
      piStack_14 = piStack_14 + 1;
    } while (iVar5 < 0x40);
    puVar2[0x40] = 1;
    puVar2[0x41] = 0;
  }
  return cVar6;
}

