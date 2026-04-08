#include "colors.h"

const Color darkGray0 = { 159, 169,171, 255 };
const Color warmGreen1 = { 43, 208, 158, 255 };
const Color coldGreen2 = { 86, 180, 210, 255 };
const Color redPink3 = { 118, 133, 255, 255 };
const Color pink4 = { 212, 219, 165, 255 };
const Color grayLavender5 = {199,158, 254, 255 };
const Color lavender6 = {238, 108, 138, 255 };
const Color autumn7 = { 254, 141, 149, 255 };
const Color lightBlue8 = { 59, 85, 162, 255 };
const Color darkBlue9 = { 104, 70, 210, 255 };
const Color darkx2Gray = { 96, 125,128, 255 }; 
const Color shiny = { 62, 124, 128, 255 };

std::vector<Color> GetCellColors()
{
    return { darkx2Gray, warmGreen1, coldGreen2, redPink3, pink4, grayLavender5, lavender6, autumn7, lightBlue8, darkBlue9, shiny}; 
}