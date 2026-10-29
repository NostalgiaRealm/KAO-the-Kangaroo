/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004088ec FUN_004088ec
 * Signature and identifiers may be inferred. Body: 004088ec-0040890a
 * Decompiler message: 
 */

byte * FUN_004088ec(byte *param_1)

{
  byte *pbVar1;
  byte bVar2;
  byte *pbVar3;
  
  pbVar1 = param_1;
  while( true ) {
    pbVar3 = pbVar1;
    pbVar1 = pbVar3 + 1;
    bVar2 = *pbVar3;
    if (bVar2 == 0) break;
    if ((0x60 < bVar2) && (bVar2 < 0x7b)) {
      *pbVar3 = bVar2 - 0x20;
    }
  }
  return param_1;
}

