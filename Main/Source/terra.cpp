/*
 *
 *  Iter Vehemens ad Necem (IVAN)
 *  Copyright (C) Timo Kiviluoto
 *  Released under the GNU General
 *  Public License
 *
 *  See LICENSING which should be included
 *  along with this file for more details
 *
 */

/* Compiled through areaset.cpp */

festring terrain::SurviveMessage() const { return CONST_S("somehow you survive"); }
festring terrain::MonsterSurviveMessage() const { return CONST_S("somehow survives"); }
const char* terrain::DeathMessage() const { return "strangely enough, you die"; }
const char* terrain::MonsterDeathVerb() const { return "dies"; }
const char* terrain::ScoreEntry() const { return "died on unfriendly terrain"; }
