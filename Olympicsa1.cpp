#include "Olympicsa1.h"

Olympics::Olympics(){
    m_ContestantToCountryLink = LinkedList<int,Country>();
    m_TeamToCountryLink = LinkedList<int,Country>();
    m_treeOfCountries = AVLTree<int,Country>();
    m_treeOfTeams = AVLTree<int,Team>();
    m_treeOfContestant = AVLTree<int,Contestant>();
}

Olympics::~Olympics()=default;
	
StatusType Olympics::add_country(int countryId, int medals){
    if(countryId<=0||medals<0){return StatusType::INVALID_INPUT;}
    if(m_treeOfCountries.find(countryId)){return StatusType::FAILURE;}
    Country newCountry(medals,countryId);
    try{
        m_treeOfCountries.insert(countryId,newCountry);
    }
    catch (...){return StatusType::ALLOCATION_ERROR;}
	return StatusType::SUCCESS;
}
	
StatusType Olympics::remove_country(int countryId){
    if(countryId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Country>* country=m_treeOfCountries.find(countryId);
    if(country == nullptr || country->Data.m_numOfContestantsInCountry > 0 || country->Data.m_numOfTeamsInCountry > 0){return StatusType::FAILURE;}
    else{
        try {
            m_treeOfCountries.remove(countryId);
        }
        catch (...){return  StatusType::ALLOCATION_ERROR;}
    }
	return StatusType::SUCCESS;
}

StatusType Olympics::add_team(int teamId,int countryId,Sport sport) {
    if (teamId <= 0 || countryId <= 0) {return StatusType::INVALID_INPUT;}
    if(int(sport)<0 || int(sport)>4){return StatusType::INVALID_INPUT;}
    Node<int,Country>* country=m_treeOfCountries.find(countryId);
    Node<int,Team>* team=m_treeOfTeams.find(teamId);
    if(country == nullptr||team != nullptr){return StatusType::FAILURE;}
    Team newTeam(teamId,sport);
    try 
    {
        m_treeOfTeams.insert(teamId,newTeam);
        team=m_treeOfTeams.find(teamId);
    }
    catch (...){return StatusType::ALLOCATION_ERROR;}
    team->Data.m_CountryId=countryId;
    country->Data.m_numOfTeamsInCountry+=1;
    team->Data.m_linkToMyCountry=m_TeamToCountryLink.insert(country); //add the pointer between the country and team
    return StatusType::SUCCESS;
}

StatusType Olympics::remove_team(int teamId){
    if(teamId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Team>* team=m_treeOfTeams.find(teamId);
    if(team == nullptr){return StatusType::FAILURE;}
    if(team->Data.m_numOfContestantsInTeam > 0){return StatusType::FAILURE;}
    try {
        team->Data.m_linkToMyCountry->element->Data.m_numOfTeamsInCountry-=1;
        m_TeamToCountryLink.remove(team->Data.m_linkToMyCountry);//remove the node in the list that connects country and team
        team->Data.m_linkToMyCountry=nullptr;
        m_treeOfTeams.remove(teamId);
    }
    catch (...){return  StatusType::ALLOCATION_ERROR;}
    return StatusType::SUCCESS;

}
	
StatusType Olympics::add_contestant(int contestantId ,int countryId,Sport sport,int strength){
    if(contestantId<=0||countryId<=0||strength<0){return StatusType::INVALID_INPUT;}
    if(int(sport)<0 || int(sport)>4){return StatusType::INVALID_INPUT;}
    Node<int,Contestant>* contestant=m_treeOfContestant.find(contestantId);
    Node<int,Country>* country=m_treeOfCountries.find(countryId);
    if(contestant!= nullptr||country== nullptr){return StatusType::FAILURE;}
    Contestant newContestant(contestantId,sport,strength);
    try{
        m_treeOfContestant.insert(contestantId,newContestant);
        country->Data.m_numOfContestantsInCountry+=1;
        contestant=m_treeOfContestant.find(contestantId);
        contestant->Data.m_linkToCountry=m_ContestantToCountryLink.insert(country);
    }
    catch (...){return StatusType::ALLOCATION_ERROR;}
	return StatusType::SUCCESS;
}
	
StatusType Olympics::remove_contestant(int contestantId){
    if(contestantId<=0) {return StatusType::INVALID_INPUT;}
    Node<int,Contestant>* contestant=m_treeOfContestant.find(contestantId);
    if(contestant == nullptr){return StatusType::FAILURE;}
    if(contestant->Data.m_numOfTeamsIn > 0){return StatusType::FAILURE;}
    try{
        contestant->Data.m_linkToCountry->element->Data.m_numOfContestantsInCountry-=1;
        m_ContestantToCountryLink.remove(contestant->Data.m_linkToCountry);//delete node from the connecting list
        contestant->Data.m_linkToCountry=nullptr;
        m_treeOfContestant.remove(contestantId);
    }
    catch (...){return  StatusType::ALLOCATION_ERROR;}
    return StatusType::SUCCESS;
}
	
StatusType Olympics::add_contestant_to_team(int teamId,int contestantId){
    if(teamId<=0||contestantId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Contestant>* contestant=m_treeOfContestant.find(contestantId);
    Node<int,Team>* team=m_treeOfTeams.find(teamId);
    if(contestant == nullptr||team == nullptr){return StatusType::FAILURE;}
    if(contestant->Data.m_numOfTeamsIn>=3){return StatusType::FAILURE;}
    if(contestant->Data.m_sport!=team->Data.m_sport){return StatusType::FAILURE;}
    if(contestant->Data.m_linkToCountry->element->key!=team->Data.m_linkToMyCountry->element->key){return StatusType::FAILURE;}
    int whereToput=team->Data.WhatListToAddId(contestantId);
    if(team->Data.listOfContestantNum(contestantId)!=-1){return StatusType::FAILURE;}
    try{
        ContestantIDInTeam newIdInTeam(contestantId,contestant,nullptr);
        team->Data.avlTree_ID[whereToput].insert(contestantId,newIdInTeam);
        Node<int,ContestantIDInTeam>* contestantInTeam=team->Data.avlTree_ID[whereToput].find(contestantId);
        StrengthInTeam newStrength(contestant->Data.m_strength,contestantInTeam);
        team->Data.avlTree_Strength[whereToput].insert(contestant->Data.m_strength,newStrength);
        Node<int,StrengthInTeam>* strength=team->Data.avlTree_Strength[whereToput].find(newStrength);
        contestantInTeam->Data.m_myStrength=strength;
        team->Data.m_numOfPlayersInGroup[whereToput]++;
        team->Data.m_numOfContestantsInTeam++;
        team->Data.fix_trees();
        team->Data.update_maxStrengths();
        team->Data.update_austerity();
        contestant->Data.m_numOfTeamsIn+=1;
        contestant->Data.changeTeamId(teamId);
    }
    catch (...){return StatusType::ALLOCATION_ERROR;}
    return StatusType::SUCCESS;  
}

StatusType Olympics::remove_contestant_from_team(int teamId,int contestantId){
    if(teamId<=0||contestantId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Contestant>* contestant=m_treeOfContestant.find(contestantId);
    Node<int,Team>* team=m_treeOfTeams.find(teamId);
    if(contestant == nullptr||team == nullptr){return StatusType::FAILURE;}
    int inWhatTree=team->Data.listOfContestantNum(contestantId);
    if(inWhatTree==-1){return StatusType::FAILURE;}
    try
    {
        Node<int,StrengthInTeam>* toDelete=team->Data.avlTree_ID[inWhatTree].find(contestantId)->Data.m_myStrength;
        team->Data.Remove(toDelete,inWhatTree);
        team->Data.avlTree_ID[inWhatTree].remove(contestantId);
        team->Data.m_numOfPlayersInGroup[inWhatTree]--;
        team->Data.m_numOfContestantsInTeam--;
        team->Data.fix_trees();
        team->Data.update_maxStrengths();
        team->Data.update_austerity();
        contestant->Data.m_numOfTeamsIn-=1;
        contestant->Data.deleteTeamId(teamId);
    }
    catch (...){return StatusType::ALLOCATION_ERROR;}
    return StatusType::SUCCESS;
}

StatusType Olympics::update_contestant_strength(int contestantId ,int change){
    if(contestantId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Contestant>* contestant=m_treeOfContestant.find(contestantId);
    if(contestant == nullptr){return StatusType::FAILURE;}
    if(((contestant->Data.m_strength)+change)<0){return StatusType::FAILURE;}
    for(int i=0;i<3;i++)
    {
        if(contestant->Data.team_ID[i]!=0)
        {
            int team=contestant->Data.team_ID[i];
            m_treeOfTeams.find(team)->Data.updateStrength(contestantId,change);
        }
    }
    contestant->Data.m_strength+=change;
	return StatusType::SUCCESS;
}

output_t<int> Olympics::get_strength(int contestantId){
    if(contestantId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Contestant>* contestant=m_treeOfContestant.find(contestantId);
    if(contestant == nullptr){return StatusType::FAILURE;}
	return output_t<int>(contestant->Data.m_strength);
}

output_t<int> Olympics::get_medals(int countryId){
    if(countryId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Country>* country=m_treeOfCountries.find(countryId);
    if(country == nullptr){return StatusType::FAILURE;}
	return output_t<int>(country->Data.m_medals);
}

output_t<int> Olympics::get_team_strength(int teamId){
    if(teamId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Team>* team=m_treeOfTeams.find(teamId);
    if(team == nullptr){return StatusType::FAILURE;}
    return output_t<int>(team->Data.m_maxStrength);
}

StatusType Olympics::unite_teams(int teamId1,int teamId2){
    if(teamId1<=0||teamId2<=0){return StatusType::INVALID_INPUT;}
    Node<int,Team>* team1=m_treeOfTeams.find(teamId1);
    Node<int,Team>* team2=m_treeOfTeams.find(teamId2);
    if(teamId2==teamId1){return StatusType::INVALID_INPUT;}
    if(team1 == nullptr||team2 == nullptr){return StatusType::FAILURE;}
    if(teamId2==teamId1){return StatusType::INVALID_INPUT;}
    if(team1->Data.m_sport!=team2->Data.m_sport){return StatusType::FAILURE;}
    if(team1->Data.m_linkToMyCountry->element->key!=team2->Data.m_linkToMyCountry->element->key)
    {return StatusType::FAILURE;}
    if(team1->Data.m_numOfContestantsInTeam==0 && team2->Data.m_numOfContestantsInTeam==0)
    {
        team1->Data.m_linkToMyCountry->element->Data.m_numOfTeamsInCountry-=1;
        m_TeamToCountryLink.remove(team2->Data.m_linkToMyCountry);
        team2->Data.m_linkToMyCountry=nullptr;
        m_treeOfTeams.remove(teamId2);
        return StatusType::SUCCESS;
    }
    team1->Data.makeUnited(team2->Data);
    team2->Data.intilliazeAtferUnite();
    team1->Data.fix_trees();
    team1->Data.update_maxStrengths();
    team1->Data.update_austerity();
    team1->Data.m_linkToMyCountry->element->Data.m_numOfTeamsInCountry-=1;
    m_TeamToCountryLink.remove(team2->Data.m_linkToMyCountry);
    m_treeOfTeams.remove(teamId2);
	return StatusType::SUCCESS;
}

StatusType Olympics::play_match(int teamId1,int teamId2){
    if(teamId1<=0||teamId2<=0||teamId2==teamId1){return StatusType::INVALID_INPUT;}
    Node<int,Team>* team1=m_treeOfTeams.find(teamId1);
    Node<int,Team>* team2=m_treeOfTeams.find(teamId2);
    if(team1 == nullptr||team2 == nullptr){return StatusType::FAILURE;}
    if(team1->Data.m_sport!=team2->Data.m_sport){return StatusType::FAILURE;}
    int medalsTeam1=get_medals(team1->Data.m_CountryId).ans();
    int medalsTeam2=get_medals(team2->Data.m_CountryId).ans();
    int strengthTeam1=get_team_strength(teamId1).ans();
    int strengthTeam2=get_team_strength(teamId2).ans();
    int sum1=medalsTeam1+strengthTeam1;
    int sum2=medalsTeam2+strengthTeam2;
    if(sum1>sum2){
        team1->Data.m_linkToMyCountry->element->Data.m_medals++;
    }
    else if(sum2>sum1){
        team2->Data.m_linkToMyCountry->element->Data.m_medals++;
    }
	return StatusType::SUCCESS;
}

output_t<int> Olympics::austerity_measures(int teamId){
    if(teamId<=0){return StatusType::INVALID_INPUT;}
    Node<int,Team>* team=m_treeOfTeams.find(teamId);
    if(team == nullptr){return StatusType::FAILURE;}
    if(team->Data.m_numOfContestantsInTeam<3){return StatusType::FAILURE;}
    return output_t<int>(team->Data.m_austerity);
}
