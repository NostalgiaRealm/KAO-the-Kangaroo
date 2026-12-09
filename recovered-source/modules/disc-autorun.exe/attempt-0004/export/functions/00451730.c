/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00451730 FUN_00451730
 * Signature and identifiers may be inferred. Body: 00451730-0045179b
 * Decompiler message: 
 */

undefined1 FUN_00451730(int param_1)

{
  byte bVar1;
  char cVar2;
  
  if (*(char *)(param_1 + 0x209) != '\0') {
    bVar1 = *(byte *)(param_1 + 0x209);
    if ((bVar1 == 1) || (bVar1 == 4)) {
      cVar2 = '\x01';
    }
    else {
      cVar2 = '\0';
    }
    if (cVar2 == *(char *)(param_1 + 0x1f8)) {
      if ((bVar1 == 2) || (bVar1 == 5)) {
        cVar2 = '\x01';
      }
      else {
        cVar2 = '\0';
      }
      if (((cVar2 == *(char *)(param_1 + 0x1f9)) &&
          (*(int *)(&DAT_0047bb70 + (bVar1 & 0x7f) * 4) == *(int *)(param_1 + 0x1fc))) &&
         (*(char *)(param_1 + 0x215) == '\0')) goto LAB_00451795;
    }
    *(undefined1 *)(param_1 + 0x209) = 0;
  }
LAB_00451795:
  return *(undefined1 *)(param_1 + 0x209);
}

