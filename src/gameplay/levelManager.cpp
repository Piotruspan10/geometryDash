#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <algorithm>
#include <filesystem>
#include <ctime>

#include <iostream>
#include "nlohmann/json.hpp"

#include "levelManager.h"
#include "objects.h"

LevelManager::LevelManager(sf::RenderWindow& windowT) :
    window(windowT){

}

        void LevelManager::zróbNowyTag(nlohmann::json data){
            for(auto const& x:zapisyPoziomów){
                if(x.tag==data["tag"]) data["tag"] = std::to_string(std::rand(​timespec_get())), zróbNowyTag(data);
            }
            
        }

void LevelManager::loadLevelFiles(){
    levelFiles.clear();
    for(const auto& f : findFiles("assets/levels",".json")){
        std::pair<std::string,std::string>tempPathSave;
        tempPathSave.first=f.string();

        std::ifstream level(f.string());
                if(!level.good()){
            tempPathSave.second="-1";
            std::cout<<"ERROR - COULDNT OPEN LEVEL\n";
            continue;
        }
        nlohmann::json data;
        bool zmiany=false;

        if(level.peek()==std::ifstream::traits_type::eof()){
            data=nlohmann::json::object();
            data["tag"]=std::to_string(std::rand());
            zróbNowyTag(data);
            zmiany=true;
        } else {
            level>>data;
        }

        if(!data.contains("tag")){
            data["tag"] = std::to_string(std::rand());
            zróbNowyTag(data);
            zmiany=true;
        }
        tempPathSave.second=data["tag"];
        if(!data.contains("poziom")) data["poziom"]="0,", zmiany=true;
        if(!data.contains("nazwa")) data["nazwa"] = tempPathSave.second, zmiany=true;
        if(zmiany){
            level.close();
            std::ofstream updatedLevel(f);
            updatedLevel<<data.dump(4);
        }

        levelFiles.push_back(tempPathSave);
    }
    std::sort(levelFiles.begin(),levelFiles.end());
}

#pragma region Mapa
void LevelManager::stringToVector(const std::vector<std::string>& LevelPatern){
    LevelTemplate.clear();
    monety=0;
    int maxColumns=0;
    for(const auto& s : LevelPatern){
        int columns=static_cast<int>(std::count(s.begin(),s.end(),','));
        if(!s.empty() && s.back()!=','){
            columns++;
        }
        maxColumns=std::max(maxColumns,columns);
    }
    LevelTemplate.resize(maxColumns);
    for(int x=0; x<LevelPatern.size(); x++){
        std::string tymczasowy;
        int LiczpaLiczb=0;
        cosDoBlokuw lepszyTymczasowy;
        for(int j=0; j<LevelPatern[x].size(); j++){
            
            if(LevelPatern[x][j]==','){
                lepszyTymczasowy.rodzaj=std::stoi(tymczasowy);
                LevelTemplate[LiczpaLiczb].push_back(lepszyTymczasowy);
                if(lepszyTymczasowy.rodzaj==10) monety++;
                tymczasowy="";
                LiczpaLiczb++;
                lepszyTymczasowy.obrut=0;
                
            }
            else if(LevelPatern[x][j]>='a' && LevelPatern[x][j]<='z'){
                lepszyTymczasowy.obrut=(LevelPatern[x][j]-'a')*15;
            }
            else if(LevelPatern[x][j]>='A' && LevelPatern[x][j]<='Z'){
                lepszyTymczasowy.obrut=(LevelPatern[x][j]-'A')*15;
            }
            else if(LevelPatern[x][j]>='0' && LevelPatern[x][j]<='9'){
                tymczasowy+=LevelPatern[x][j];
            }
            else tymczasowy="";
        }
    }

    //kiedy skończyć level (mozńa zmieniać tą dodatnią wartość)
    endLevelDistance=maxColumns*tileSize.x + 1210.f;

    levelBottom = tileSize.x * LevelPatern.size();
}

//wkładać nazwe pliku
void LevelManager::readLevel(const std::string& fileName){
    std::string levelLine;
    nlohmann::json data;
    std::ifstream LevelTxt;


    LevelTxt.open(fileName);
    LevelTxt >> data;
    tagAktualnegoLevela=data["tag"];

    std::vector<std::string> levelPatern;
    for (const auto& line : data["poziom"]) {
        levelPatern.push_back(line);
    }
    stringToVector(levelPatern);
    vMonety.resize(monety);
    LevelTxt.close();
}

void LevelManager::createObject(int nr,float ob,const sf::Vector2f& xy){
    if(nr==0){
        return;
    }
    else if(nr==int(ObjectType::block)){
        objects.push_back(std::make_unique<Block>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::spike)){
        objects.push_back(std::make_unique<Spike>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::shortSpike)){
        objects.push_back(std::make_unique<ShortSpike>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::spikeFloor)){
        objects.push_back(std::make_unique<SpikeFloor>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::platform)){
        objects.push_back(std::make_unique<Platform>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::portalCube)){
        objects.push_back(std::make_unique<CubePortal>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::portalShip)){
        objects.push_back(std::make_unique<ShipPortal>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::jumpPadYellow)){
        objects.push_back(std::make_unique<JumpPadYellow>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::orbYellow)){
        objects.push_back(std::make_unique<OrbYellow>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::coin)){
        objects.push_back(std::make_unique<Coin>(xy, ob, tileSize, któraMoneta));
        któraMoneta++;
    }
}

//wkładać kolumne
void LevelManager::createColumn(int x){
    if(pojawionaKolumna>=LevelTemplate.size()){
        return;
    }
    for(int y=0, wiersz=0; y<LevelTemplate[x].size(); y++, wiersz++){   
        sf::Vector2f xy{x*(tileSize.x),tileSize.y*wiersz};
        createObject(LevelTemplate[x][y].rodzaj, LevelTemplate[x][y].obrut, xy);
    }
    pojawionaKolumna++;
}
void LevelManager::createColumn2(int x){
    if(pojawionaKolumna>=LevelTemplate.size()){
        return;
    }
    for(int y=0, wiersz=0; y<LevelTemplate[x].size(); y++, wiersz++){   
        sf::Vector2f xy{earlyObjectSpawnDistance-(levelProgress-spawnNewColumnDistance),tileSize.y*wiersz};
        createObject(LevelTemplate[x][y].rodzaj, LevelTemplate[x][y].obrut, xy);
    }
    pojawionaKolumna++;
}


#pragma region Level
void LevelManager::createPierwszyEkran(){
    for(int x=0; x<LevelTemplate.size(); x++){
        if(x<=CONST::windowSizeX/tileSize.x){
            createColumn(x);
        }
    }
    levelProgress=pojawionaKolumna*tileSize.x;
    spawnNewColumnDistance=levelProgress;
    
}

void LevelManager::createReszteLevela(){
    
    if(spawnNewColumnDistance<=levelProgress){
        createColumn2(pojawionaKolumna);
        spawnNewColumnDistance+=tileSize.x;
    }
}

void LevelManager::przesunWszystkoWLewo(float dt){
    for(auto& o : objects){
        o->setPosition(sf::Vector2f{o->getPos().x - dt*levelSpeed,o->getPos().y});
    }
}

void LevelManager::usunNiepotrzebnyLevel(){
    objects.erase(
        std::remove_if(objects.begin(), objects.end(),
            [this](const std::unique_ptr<BaseObject>& object) {
                return object->getPos().x <= objectDespawnDistance;
            }),
        objects.end()
    );
}

void LevelManager::ruszanieKamerą(float dt){
    if(pojawionaKolumna==LevelTemplate.size()){
        sf::View view = window.getView();
        view.setCenter(view.getCenter() - sf::Vector2f(levelSpeed * dt, 0.f));
        window.setView(view);
        objectDespawnDistance-=levelSpeed*dt;
    }
}
#pragma endregion
#pragma endregion
#pragma region Stats Of Levels

void LevelManager::SprawdzCzyIstniejeZapis(){
    loadLevelFiles();

    for (int i = 0; i < levelFiles.size(); i++){
        std::ifstream LevelTxt;
        std::string levelName = "level" + std::to_string(i + 1);
        nlohmann::json dataLevel, dataZapis;
        std::string tagLevel, tagZapis;
        std::string nazwaLevel;

        LevelTxt.open(levelFiles[i].first);
        LevelTxt >> dataLevel;
        tagLevel = dataLevel["tag"];
        nazwaLevel=dataLevel["nazwa"];
        LevelTxt.close();
        LevelTxt.clear();

        LevelTxt.open("assets/levels/zapisy/statystyki.json");
        if (LevelTxt.peek() == std::ifstream::traits_type::eof()) {
            dataZapis["saves"] = nlohmann::json::object();
        } else {
            LevelTxt >> dataZapis;
        }
        bool pasującyTag=false;
        if (dataZapis.contains("saves") && dataZapis["saves"].is_object()) {
            for (const auto &x : dataZapis["saves"].items()){
                if(tagLevel==x.value()["tag"]){
                    pasującyTag=true;
                    break;
                }
            }
        }
        LevelTxt.close();
        LevelTxt.clear();
        if (pasującyTag == false) {
            nlohmann::json dataForSaves;
            dataForSaves["saves"] = nlohmann::json::object();

            int y = 1;
            for (const auto& x : zapisyPoziomów) {
                std::string key = "level" + std::to_string(y);

                dataForSaves["saves"][key]["tag"]     = x.tag;
                dataForSaves["saves"][key]["procent"] = x.procentPrzejścia;
                dataForSaves["saves"][key]["monety"]  = x.monety;
                dataForSaves["saves"][key]["nazwa"] = x.nazwa;

                y++;
            }

            std::string key = "level" + std::to_string(y);
            dataForSaves["saves"][key]["tag"]     = dataLevel["tag"];
            dataForSaves["saves"][key]["procent"] = 0;
            dataForSaves["saves"][key]["monety"]  = {false,false,false};
            dataForSaves["saves"][key]["nazwa"] = nazwaLevel;

            std::ofstream LevelJson("assets/levels/zapisy/statystyki.json");
            if (LevelJson.is_open()) {
                LevelJson << dataForSaves.dump(4);
                LevelJson.close();

                Save newSave;
                newSave.tag = tagLevel;
                newSave.procentPrzejścia = 0;
                newSave.nazwa = nazwaLevel;
                zapisyPoziomów.push_back(newSave);
            }
        }
        else{
            for(auto& save : zapisyPoziomów){
                if(save.tag==tagLevel){
                    save.nazwa=nazwaLevel;
                    break;
                }
            }
        }
    }
}
void LevelManager::zapisPoŚmierci(int procent, std::vector<bool>monety){

    wczytajStatyLevela();

    std::ifstream LevelTxt;
    nlohmann::json  dataZapis;
    std::string  tagZapis;

    LevelTxt.open("assets/levels/zapisy/statystyki.json");
    LevelTxt >> dataZapis;

    //czy istnieje zapis
    bool pasującyTag=false;
    for (const auto &x : dataZapis["saves"].items()){
        if(tagAktualnegoLevela==x.value()["tag"]){
            pasującyTag=true;
            break;
        }
    }

    LevelTxt.close();
    LevelTxt.clear();

    //jeśli nie istnijei to napraw i sprawdż czy się udało
    if (pasującyTag == false) {
        SprawdzCzyIstniejeZapis();
        for (const auto &x : dataZapis["saves"].items()){
            if(tagAktualnegoLevela==x.value()["tag"]){
                pasującyTag=true;
                break;
            }
        }
    }

    if(pasującyTag == true){
        nlohmann::json dataForSaves;
        dataForSaves["saves"] = nlohmann::json::object();

        int y = 1;
        for (auto& x : zapisyPoziomów) {
            if(x.tag==tagAktualnegoLevela){
                if(procent<x.procentPrzejścia) procent=x.procentPrzejścia;
                if(monety.size()<x.monety.size()) monety.resize(x.monety.size(), false);
                for(int i=0; i<x.monety.size(); i++){
                    if(x.monety[i]==true) monety[i]=true;
                }
                x.procentPrzejścia=procent;
                x.monety=monety;
                std::string key = "level" + std::to_string(y);

                dataForSaves["saves"][key]["tag"]     = x.tag;
                dataForSaves["saves"][key]["procent"] = procent;
                dataForSaves["saves"][key]["monety"]  = monety;
                dataForSaves["saves"][key]["nazwa"]  = x.nazwa;

                y++;
            }
            else{
                std::string key = "level" + std::to_string(y);

                dataForSaves["saves"][key]["tag"]     = x.tag;
                dataForSaves["saves"][key]["procent"] = x.procentPrzejścia;
                dataForSaves["saves"][key]["monety"]  = x.monety;
                dataForSaves["saves"][key]["nazwa"]  = x.nazwa;

                y++;
            }

        }
        std::ofstream LevelJson("assets/levels/zapisy/statystyki.json");
        if (LevelJson.is_open()) {
            LevelJson << dataForSaves.dump(4);
        }
    }
}

void LevelManager::wczytajStatyLevela(){
    nlohmann::json zapisOgólny;
    zapisyPoziomów.resize(0);

    std::ifstream LevelTxt("assets/levels/zapisy/statystyki.json");
    if (LevelTxt.peek() == std::ifstream::traits_type::eof()) {
        zapisOgólny["saves"] = nlohmann::json::object();
    } else {
        LevelTxt >> zapisOgólny;
    }
    for(const auto& x: zapisOgólny["saves"].items()){
        Save tymczasowyZapis;

        if(tymczasowyZapis.monety.size()!=x.value()["monety"].size()) tymczasowyZapis.monety.resize(x.value()["monety"].size());
        for(int i=0; i<x.value()["monety"].size(); i++) tymczasowyZapis.monety[i]=x.value()["monety"][i];
        
        if(x.value().contains("procent")){
            tymczasowyZapis.procentPrzejścia=x.value()["procent"];
        }
        else tymczasowyZapis.procentPrzejścia=0;
        if(x.value().contains("nazwa")){
        tymczasowyZapis.nazwa=x.value()["nazwa"];
        }
        if(x.value().contains("tag")){
            tymczasowyZapis.tag=x.value()["tag"];
        }
        else tymczasowyZapis.tag="-1";
        if(tymczasowyZapis.tag=="-1") break;
        
        auto existingSave = std::find_if(zapisyPoziomów.begin(), zapisyPoziomów.end(),
            [&tymczasowyZapis](const Save& save){ return save.tag==tymczasowyZapis.tag; });
        if(existingSave==zapisyPoziomów.end()){
            zapisyPoziomów.push_back(tymczasowyZapis);
        }
        else{
            existingSave->procentPrzejścia=std::max(existingSave->procentPrzejścia, tymczasowyZapis.procentPrzejścia);
            if(existingSave->monety.size()<tymczasowyZapis.monety.size()){
                existingSave->monety.resize(tymczasowyZapis.monety.size(), false);
            }
            for(size_t i=0; i<tymczasowyZapis.monety.size(); i++){
                existingSave->monety[i]=existingSave->monety[i] || tymczasowyZapis.monety[i];
            }
            if(existingSave->nazwa.empty()){
                existingSave->nazwa=tymczasowyZapis.nazwa;
            }
        }
    }
    SprawdzCzyIstniejeZapis();
}

// zrobić zapisywanie i nadpisywanie pliku z statystykami poziomów
void LevelManager::zapiszStatyLevela(){
    int procent;
    procent=(levelProgress/endLevelDistance)*100;
    if(!levelEnded){
        for(auto&& x: vMonety){
            x=false;
        }
    }
    zapisPoŚmierci(procent, vMonety);
}

#pragma endregion






void LevelManager::resetLevel(){
    objects.clear();
    któraMoneta=0;
    levelProgress = 0.f;
    pojawionaKolumna=0;
    levelEnded=false;
    createPierwszyEkran();
    objectDespawnDistance=-tileSize.x;
    window.setView(makeLogicalView(window.getSize()));
    
}

void LevelManager::updateLevel(float dt){
    if(levelProgress>endLevelDistance){
        levelEnded=true;
        objects.clear();
        return;
    }
    
    
    createReszteLevela();
    ruszanieKamerą(dt);
    przesunWszystkoWLewo(dt);
    levelProgress+=levelSpeed*dt;
    usunNiepotrzebnyLevel();
    

}