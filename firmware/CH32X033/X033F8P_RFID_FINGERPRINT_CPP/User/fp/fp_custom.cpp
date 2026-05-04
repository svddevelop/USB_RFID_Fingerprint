#include "fp_custom.h"

#include "ch32x035.h"
#include "USB/usb_cdc.h"

__code char c_tag_fpmsg[]       =          "<fp_msg msg_id=";
__code char c_tag_fpmsgclose[]  =     "</fp_msg>\r\n";
__code char c_msg_waitfp[]      =     "Waiting for valid finger to enroll as #";
__code char c_msg_imgtaken[]    =     "Image taken";
__code char c_msg_commerr[]     =     "Communication error";
__code char c_msg_imgerr[]      =     "Imaging error";
__code char c_msg_unknerr[]     =     "Unknown error";
__code char c_msg_imgconv[]     =     "Image converted";
__code char c_msg_imgmessy[]    =     "Image too messy";
__code char c_msg_cnfff[]       =     "Could not find fingerprint features";
__code char c_msg_invimg[]      =     "invalid image";
__code char c_msg_removef[]     =     "Remove finger";
__code char c_msg_placef[]      =     "Place same finger again";
__code char c_msg_stored[]      =     " Stored!";
__code char c_msg_cnsitl[]      =     "Could not store in that location";
__code char c_msg_errwrite[]    =     "Error writing to flash";

__code char c_msg_deleted[]     =     "Deleted!";
__code char c_msg_cnditl[]      =     "Could not delete in that location";

/*
__code char c_msg_[] =     "";
__code char c_msg_[] =     "";
__code char c_msg_[] =     "";
__code char c_msg_[] =     "";
__code char c_msg_[] =     "";
__code char c_msg_[] =     "";
__code char c_msg_[] =     "";
__code char c_msg_[] =     "";
*/

void FPMessage(const int a_msg_id, const char *a_msg){

    CDC_writeString(c_tag_fpmsg);
    CDC_writeDec(a_msg_id);
    CDC_write('>');
    CDC_writeString(a_msg);
    CDC_writeString(c_tag_fpmsgclose);
    CDC_flush();

}

int getFingerprintIDez( uint16_t *a_fp_confidence) {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK)  return -1;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK)  return -1;

  p = finger.fingerFastSearch();
  if (p != FINGERPRINT_OK)  return -1;

  // found a match!
  *a_fp_confidence = finger.confidence;
  //CDC_writeString("Found ID #"); CDC_writeDec(finger.fingerID);
  //CDC_writeString(" with confidence of "); CDC_writeDec(finger.confidence);
  //CDC_flush();
  return finger.fingerID;
}


//////////////////////////////////////////////////


uint8_t getFingerprintEnroll() {

  int p = -1;
  FPMessage(103, c_msg_waitfp); //CDC_writeDec(fp_slot_id);
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
    switch (p) {
    case FINGERPRINT_OK:
      FPMessage(104, c_msg_imgtaken);
      break;
    case FINGERPRINT_NOFINGER:
      //CDC_writeLine("\r\n.");
      break;
    case FINGERPRINT_PACKETRECIEVEERR:
      FPMessage(105, c_msg_commerr);
      break;
    case FINGERPRINT_IMAGEFAIL:
      FPMessage(106, c_msg_imgerr);
      break;
    default:
      FPMessage(107, c_msg_unknerr);
      break;
    }

    CDC_flush();
  }

  // OK success!

  p = finger.image2Tz(1);
  switch (p) {
    case FINGERPRINT_OK:
      FPMessage(108, c_msg_imgconv);
      break;
    case FINGERPRINT_IMAGEMESS:
      FPMessage(109, c_msg_imgmessy);
      return p;
    case FINGERPRINT_PACKETRECIEVEERR:
      FPMessage(105, c_msg_commerr);
      return p;
    case FINGERPRINT_FEATUREFAIL:
      FPMessage(110, c_msg_cnfff);
      return p;
    case FINGERPRINT_INVALIDIMAGE:
      FPMessage(111, c_msg_invimg);
      return p;
    default:
      FPMessage(107, c_msg_unknerr);
      return p;
  }
   
  CDC_flush();
  FPMessage(112, c_msg_removef);
  DLY_ms(1000);
  p = 0;
  while (p != FINGERPRINT_NOFINGER) {
    p = finger.getImage();
  }
  //CDC_writeString("ID "); CDC_writeDec(fp_slot_id);
  p = -1;
  FPMessage(113, c_msg_placef);
  //CDC_flush();
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
    switch (p) {
    case FINGERPRINT_OK:
      //CDC_writeLine("Image taken");
      break;
    case FINGERPRINT_NOFINGER:
      //CDC_writeLine(".");
      break;
    case FINGERPRINT_PACKETRECIEVEERR:
      FPMessage(105, c_msg_commerr);
      break;
    case FINGERPRINT_IMAGEFAIL:
      FPMessage(106, c_msg_imgerr);
      break;
    default:
      FPMessage(107, c_msg_unknerr);
      break;
    }
  }

  // OK success!

  // p = finger.image2Tz(2);
  // switch (p) {
  //   case FINGERPRINT_OK:
  //     CDC_writeLine("Image converted");
  //     break;
  //   case FINGERPRINT_IMAGEMESS:
  //     CDC_writeLine("Image too messy");
  //     return p;
  //   case FINGERPRINT_PACKETRECIEVEERR:
  //     CDC_writeLine("Communication error");
  //     return p;
  //   case FINGERPRINT_FEATUREFAIL:
  //     CDC_writeLine("Could not find fingerprint features");
  //     return p;
  //   case FINGERPRINT_INVALIDIMAGE:
  //     CDC_writeLine("Could not find fingerprint features");
  //     return p;
  //   default:
  //     CDC_writeLine("Unknown error");
  //     return p;
  // }

  // // OK converted!
  // CDC_flush();
  // CDC_writeString("Creating model for #");  CDC_writeDec(fp_slot_id);
  // CDC_flush();

   p = finger.createModel();
  // if (p == FINGERPRINT_OK) {
  //   CDC_writeLine("\r\nPrints matched!");
  // } else if (p == FINGERPRINT_PACKETRECIEVEERR) {
  //   CDC_writeLine("\r\nCommunication error");
  //   return p;
  // } else if (p == FINGERPRINT_ENROLLMISMATCH) {
  //   CDC_writeLine("\r\nFingerprints did not match");
  //   return p;
  // } else {
  //   CDC_writeLine("\r\nUnknown error");
  //   return p;
  // }

  //CDC_writeString("ID "); CDC_writeDec(fp_slot_id);
  p = finger.storeModel(fp_slot_id);
  if (p == FINGERPRINT_OK) {
    FPMessage(114, c_msg_stored);
  } else if (p == FINGERPRINT_PACKETRECIEVEERR) {
    FPMessage(105, c_msg_commerr);
    return p;
  } else if (p == FINGERPRINT_BADLOCATION) {
    FPMessage(115, c_msg_cnsitl);
    return p;
  } else if (p == FINGERPRINT_FLASHERR) {
    FPMessage(116, c_msg_errwrite);
    return p;
  } else {
    FPMessage(107, c_msg_unknerr);
    return p;
  }

  return true;
}


///////////////////////////////////////////////////

uint8_t deleteFingerprint(uint8_t id) {
  uint8_t p = -1;

  p = finger.deleteModel(id);

  if (p == FINGERPRINT_OK) {
    FPMessage(117, c_msg_deleted);
  } else if (p == FINGERPRINT_PACKETRECIEVEERR) {
    FPMessage(105, c_msg_commerr);
    return p;
  } else if (p == FINGERPRINT_BADLOCATION) {
    FPMessage(118, c_msg_cnditl);
    return p;
  } else if (p == FINGERPRINT_FLASHERR) {
    FPMessage(116, c_msg_errwrite);
    return p;
  } else {
    FPMessage(107, c_msg_unknerr); //Serial.println(p, HEX);
    return p;
  }

  return -1;
}


