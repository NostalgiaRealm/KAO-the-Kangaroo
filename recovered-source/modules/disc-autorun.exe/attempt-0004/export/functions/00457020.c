/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457020 FUN_00457020
 * Signature and identifiers may be inferred. Body: 00457020-0045704d
 * Decompiler message: 
 */

undefined4 FUN_00457020(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined3 uVar4;
  undefined4 auStack_3c [6];
  undefined1 local_23;
  
  uVar2 = FUN_00456d68(param_1,auStack_3c);
  uVar3 = CONCAT31((int3)((uint)uVar2 >> 8),local_23) & 0xffffff03;
  cVar1 = (char)uVar3;
  uVar4 = (undefined3)(uVar3 >> 8);
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else if (cVar1 == '\x01') {
    uVar2 = CONCAT31(uVar4,2);
  }
  else if (cVar1 == '\x02') {
    uVar2 = CONCAT31(uVar4,1);
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

