#include "Team.h"
#include <math.h>

int Team::WhatListToAddId(int NewId) // check in what tree to add the node complexity O(1)
{
    Node<int,ContestantIDInTeam>* keyLargestInFirst=avlTree_ID[0].findLargest();
    if(keyLargestInFirst == nullptr)
    {
        ifTwoIsEmpty:Node<int,ContestantIDInTeam>* keyLargestInSecond=avlTree_ID[1].findLargest();
        if(keyLargestInSecond==nullptr || NewId>keyLargestInSecond->key){return 2;}
        return 1;
    }
    if(NewId<keyLargestInFirst->key){return 0;}
    goto ifTwoIsEmpty;
}

void Team::fix_trees()//function to fix the trees after insertion to the team complexity O(log(n))
{
    if(abs(m_numOfPlayersInGroup[0]-m_numOfPlayersInGroup[2])==2)
    {
        if(m_numOfPlayersInGroup[0]>m_numOfPlayersInGroup[2])
        {
            for(int i=0;i<2;i++)
            {
                Node<int,ContestantIDInTeam>* change1=avlTree_ID[i].findLargest();
                avlTree_ID[i+1].insert(change1->key,change1->Data);
                Node<int,StrengthInTeam>* strength=avlTree_Strength[i].find(change1->Data.m_myStrength->Data);
                Add(strength,i+1);
                Node<int,StrengthInTeam>* newStrength=avlTree_Strength[i+1].find(strength->Data);
                Node<int,ContestantIDInTeam>* newContestant=avlTree_ID[i+1].find(change1->key);
                newContestant->Data.m_myStrength=newStrength;
                newStrength->Data.m_contestantStrength=newContestant;
                Remove(strength,i);
                avlTree_ID[i].remove(change1->key);
                m_numOfPlayersInGroup[i]-=1;
                m_numOfPlayersInGroup[i+1]+=1;
            }
        }
        else
        {
            for(int i=2;i>0;i--)
            {
                Node<int,ContestantIDInTeam>* change1=avlTree_ID[i].findSmallest();
                avlTree_ID[i-1].insert(change1->key,change1->Data);
                Node<int,StrengthInTeam>* strength=avlTree_Strength[i].find(change1->Data.m_myStrength->Data);
                Add(strength,i-1);
                Node<int,StrengthInTeam>* newStrength=avlTree_Strength[i-1].find(strength->Data);
                Node<int,ContestantIDInTeam>* newContestant=avlTree_ID[i-1].find(change1->key);
                newContestant->Data.m_myStrength=newStrength;
                newStrength->Data.m_contestantStrength=newContestant;
                Remove(strength,i);
                avlTree_ID[i].remove(change1->key);
                m_numOfPlayersInGroup[i]-=1;
                m_numOfPlayersInGroup[i-1]+=1;
            }
        }
    }
    else
    {
        for(int i=0;i<2;i++)
        {
            if(abs(m_numOfPlayersInGroup[i]-m_numOfPlayersInGroup[i+1])==2)
            {
                if(m_numOfPlayersInGroup[i]>m_numOfPlayersInGroup[i+1])
                {
                    Node<int,ContestantIDInTeam>* change_tree=avlTree_ID[i].findLargest();
                    avlTree_ID[i+1].insert(change_tree->key,change_tree->Data);
                    Node<int,StrengthInTeam>* strength=avlTree_Strength[i].find(change_tree->Data.m_myStrength->Data);
                    Add(strength,i+1);
                    Node<int,StrengthInTeam>* newStrength=avlTree_Strength[i+1].find(strength->Data);
                    Node<int,ContestantIDInTeam>* newContestant=avlTree_ID[i+1].find(change_tree->key);
                    newContestant->Data.m_myStrength=newStrength;
                    newStrength->Data.m_contestantStrength=newContestant;
                    Remove(strength,i);
                    avlTree_ID[i].remove(change_tree->key);
                    m_numOfPlayersInGroup[i]-=1;
                    m_numOfPlayersInGroup[i+1]+=1;
                }
                else
                {
                    Node<int,ContestantIDInTeam>* change_tree=avlTree_ID[i+1].findSmallest();
                    avlTree_ID[i].insert(change_tree->key,change_tree->Data);
                    Node<int,StrengthInTeam>* strength=avlTree_Strength[i+1].find(change_tree->Data.m_myStrength->Data);
                    strength->Data.m_contestantStrength=change_tree;
                    Add(strength,i);
                    Node<int,StrengthInTeam>* newStrength=avlTree_Strength[i].find(strength->Data);
                    Node<int,ContestantIDInTeam>* newContestant=avlTree_ID[i].find(change_tree->key);
                    newContestant->Data.m_myStrength=newStrength;
                    newStrength->Data.m_contestantStrength=newContestant;
                    Remove(strength,i+1);
                    avlTree_ID[i+1].remove(change_tree->key);
                    m_numOfPlayersInGroup[i+1]-=1;
                    m_numOfPlayersInGroup[i]+=1;
                }
            }
        }
    }
}

void Team::update_maxStrengths()//upadte the max strengths O(log(n))
{
    if(m_numOfContestantsInTeam%3!=0){m_maxStrength=0;}
    else
    {
        m_maxStrength=0;
        for(int i=0;i<3;i++)
        {
            Node<int,StrengthInTeam>* strength=avlTree_Strength[i].findLargest();
            if(strength!=nullptr)
            {
                m_maxStrengthInAll[i] = strength->key;
                m_maxStrength+=m_maxStrengthInAll[i];
            }
            else
            {
                m_maxStrengthInAll[i]=0;
                m_maxStrength+=m_maxStrengthInAll[i];
            }
        }
    }
}

int Team::listOfContestantNum(int id)//return in what avl_tree the contestant is
{
    for(int i=0;i<3;i++)
    {
        if(avlTree_ID[i].find(id))
        {
            return i;
            break;
        }
    }
    return -1;
}

int Team::max(int strength1, int strength2, int strength3)
{
    return std::max(strength1,std::max(strength2,strength3));
}

void Team::update_austerity()//checking austerity
{
    if(m_numOfContestantsInTeam%3!=0||m_numOfContestantsInTeam<=3)
    {
        m_austerity=0;
    }
    else if(m_numOfContestantsInTeam==6)
    {
        m_austerity=caseSpecialAusterity();
    }
    else
    {
        m_austerity=0;
        m_austerity=max(max(m_maxStrength,caseOneAusterity(),caseTwoAusterity()),caseThreeAusterity(),caseFourAusterity());
        m_austerity=max(max(max(m_austerity,caseFiveAusterity(),caseSixAusterity()),caseSevenAusterity(),caseEightAusterity()),m_austerity,caseNineAusterity());
    }
}

Node<int,StrengthInTeam>* Team::findSecondMax(AVLTree<int,StrengthInTeam> tree)//find second max in strength tree
{
    return tree.findSecondLargest();
}

Node<int,StrengthInTeam>* Team::findSecondMin(AVLTree<int, StrengthInTeam> tree)//find second smallest in strength tree
{
    return tree.findSecondSmallest();
}

void Team::Remove(Node<int, StrengthInTeam>* toRemove,int index)//remove from strength tree
{
    avlTree_Strength[index].remove(toRemove->Data);
}

void Team::Add(Node<int, StrengthInTeam> *toAdd,int index)// add to strength tree
{
    avlTree_Strength[index].insert(toAdd->key,toAdd->Data);
}

void Team::intilliazeAtferUnite()//after uniting two teams the second one gets initilliazed
{
    for(int i=0;i<3;i++)
    {
        m_numOfPlayersInGroup[i]=0;
        avlTree_Strength[i].root=nullptr;
        avlTree_ID[i].root=nullptr;
    }
    
}

int Team::caseSpecialAusterity()// in case it has 6 members in the trees
{
    int arr[6];
    for(int i=0;i<3;i++)
    {
        arr[(2*i)]=avlTree_Strength[i].findLargest()->key;
        arr[(2*i)+1]=avlTree_Strength[i].findSecondLargest()->key;
    }
    int max1,max2,max3;
    max1=max2=max3=-1;
    for(int i = 0; i < 6; ++i) 
    {
        if (arr[i] > max1)
        {
            max3 = max2;
            max2 = max1;
            max1 = arr[i];
        } 
        else if (arr[i] > max2)
        {
            max3 = max2;
            max2 = arr[i];
        } 
        else if (arr[i] > max3)
        {
            max3 = arr[i];
        }
    }
    return (max1+max2+max3);
}

int Team::caseOneAusterity()
{
    Node<int,StrengthInTeam>* BestIn1=avlTree_ID[0].findLargest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* SmallestIn3=avlTree_ID[2].findSmallest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=avlTree_Strength[0].findLargest()->key;
    (max1-BestIn1->key)!=0?max1=max1:max1=avlTree_Strength[0].findSecondLargest()->key;
    max2=max(avlTree_Strength[1].findLargest()->key,SmallestIn3->key,BestIn1->key);
    max3=avlTree_Strength[2].findLargest()->key;
    (max3-SmallestIn3->key)!=0?max3=max3:max3=avlTree_Strength[2].findSecondLargest()->key;
    return (max1+max2+max3);
}

int Team::caseTwoAusterity()
{
    Node<int,StrengthInTeam>* secondSmallIn2= avlTree_ID[1].findSecondSmallest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* SmallestIn2=avlTree_ID[1].findSmallest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* SmallestIn3=avlTree_ID[2].findSmallest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=max(avlTree_Strength[0].findLargest()->key,SmallestIn2->key,secondSmallIn2->key);
    max2=avlTree_Strength[1].findLargest()->key;
    if(max2!=SmallestIn2->key && max2!=secondSmallIn2->key)
    {
        max2=std::max(max2,SmallestIn3->key);
    }
    else if(max2==SmallestIn2->key)
    {
        if(secondSmallIn2->key==avlTree_Strength[1].findSecondLargest()->key)
        {
            max2=std::max(avlTree_Strength[1].findThirdLargest()->key,SmallestIn3->key);
        }
        else
        {
            max2=std::max(avlTree_Strength[1].findSecondLargest()->key,SmallestIn3->key);
        }
    }
    else
    {
        if(SmallestIn2->key==avlTree_Strength[1].findSecondLargest()->key)
        {
            max2=std::max(avlTree_Strength[1].findThirdLargest()->key,SmallestIn3->key);
        }
        else
        {
            max2=std::max(avlTree_Strength[1].findSecondLargest()->key,SmallestIn3->key);
        }
    }
    max3=avlTree_Strength[2].findLargest()->key;
    (max3-SmallestIn3->key)!=0?max3=max3:max3=avlTree_Strength[2].findSecondLargest()->key;
    return (max1+max2+max3);
}

int Team::caseThreeAusterity()
{
    Node<int,StrengthInTeam>* BestIn1=avlTree_ID[0].findLargest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* BestIn2= avlTree_ID[1].findLargest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* secondBestIn2= avlTree_ID[1].findSecondLargest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=avlTree_Strength[0].findLargest()->key;
    (max1-BestIn1->key)!=0?max1=max1:max1=avlTree_Strength[0].findSecondLargest()->key;
    max2=avlTree_Strength[1].findLargest()->key;
    if(max2!=secondBestIn2->key && max2!=BestIn2->key)
    {
        max2=std::max(max2,BestIn1->key);
    }
    else if(max2==BestIn2->key)
    {
        if(secondBestIn2->key==avlTree_Strength[1].findSecondLargest()->key)
        {
            max2=std::max(avlTree_Strength[1].findThirdLargest()->key,BestIn1->key);
        }
        else
        {
            max2=std::max(avlTree_Strength[1].findSecondLargest()->key,BestIn1->key);
        }
    }
    else
    {
        if(BestIn2->key==avlTree_Strength[1].findSecondLargest()->key)
        {
            max2=std::max(avlTree_Strength[1].findThirdLargest()->key,BestIn1->key);
        }
        else
        {
            max2=std::max(avlTree_Strength[1].findSecondLargest()->key,BestIn1->key);
        }
    }
    max3=max(avlTree_Strength[2].findLargest()->key,secondBestIn2->key,BestIn2->key);
    return (max1+max2+max3);
}

int Team::caseFourAusterity()
{
    Node<int,StrengthInTeam>* SmallestIn2=avlTree_ID[1].findSmallest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* SmallestIn3=avlTree_ID[2].findSmallest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=std::max(avlTree_Strength[0].findLargest()->key,SmallestIn2->key);
    max2=avlTree_Strength[1].findLargest()->key;
    (max2-SmallestIn2->key)!=0?max2=std::max(max2,SmallestIn3->key):max2=std::max(avlTree_Strength[1].findSecondLargest()->key,SmallestIn3->key);
    max3=avlTree_Strength[2].findLargest()->key;
    (max3-SmallestIn3->key)!=0?max3=max3:max3=avlTree_Strength[2].findSecondLargest()->key;
    return (std::max(caseTwoLeftOneMiddle(),(max1+max2+max3)));
}

int Team::caseFiveAusterity()
{
    Node<int,StrengthInTeam>* SmallestIn2=avlTree_ID[1].findSmallest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=std::max(avlTree_Strength[0].findLargest()->key,SmallestIn2->key);
    max2=avlTree_Strength[1].findLargest()->key;
    (max2-SmallestIn2->key)!=0?max2=max2:max2=avlTree_Strength[1].findSecondLargest()->key;
    max3=avlTree_Strength[2].findLargest()->key;
    return (max1+max2+max3);

}

int Team::caseSixAusterity()
{
    Node<int,StrengthInTeam>* SmallestIn3=avlTree_ID[2].findSmallest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=avlTree_Strength[0].findLargest()->key;
    max2=std::max(avlTree_Strength[1].findLargest()->key,SmallestIn3->key);
    max3=avlTree_Strength[2].findLargest()->key;
    (max3-SmallestIn3->key)!=0?max3=max3:max3=avlTree_Strength[2].findSecondLargest()->key;
    return (max1+max2+max3);
}

int Team::caseSevenAusterity()
{
    Node<int,StrengthInTeam>* BestIn1=avlTree_ID[0].findLargest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=avlTree_Strength[0].findLargest()->key;
    (max1-BestIn1->key)!=0?max1=max1:max1=avlTree_Strength[0].findSecondLargest()->key;
    max2=std::max(avlTree_Strength[1].findLargest()->key,BestIn1->key);
    max3=avlTree_Strength[2].findLargest()->key;
    return (max1+max2+max3);
}

int Team::caseEightAusterity()
{
    Node<int,StrengthInTeam>* BestIn2= avlTree_ID[1].findLargest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=avlTree_Strength[0].findLargest()->key;
    max2=avlTree_Strength[1].findLargest()->key;
    (max2-BestIn2->key)!=0?max2=max2:max2=avlTree_Strength[1].findSecondLargest()->key;
    max3=std::max(avlTree_Strength[2].findLargest()->key,BestIn2->key);
    return (max1+max2+max3);
}

int Team::caseNineAusterity()
{
    Node<int,StrengthInTeam>* BestIn1=avlTree_ID[0].findLargest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* BestIn2=avlTree_ID[1].findLargest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=avlTree_Strength[0].findLargest()->key;
    (max1-BestIn1->key)!=0?max1=max1:max1=avlTree_Strength[0].findSecondLargest()->key;
    max2=avlTree_Strength[1].findLargest()->key;
    (max2-BestIn2->key)!=0?max2=std::max(max2,BestIn1->key):max2=std::max(avlTree_Strength[1].findSecondLargest()->key,BestIn1->key);
    max3=std::max(avlTree_Strength[2].findLargest()->key,BestIn2->key);
    return (std::max((max1+max2+max3),caseTwoRightOneMiddle()));
}

void Team::updateStrength(int contestantID,int change)//update strength to the contestant in the team
{
    int treeNum=listOfContestantNum(contestantID);
    Node<int,ContestantIDInTeam>* contestant=avlTree_ID[treeNum].find(contestantID);
    int current=contestant->Data.m_myStrength->key;
    int newStrength=current+change;
    Remove(contestant->Data.m_myStrength,treeNum);
    StrengthInTeam updated(newStrength,contestant);
    avlTree_Strength[treeNum].insert(newStrength,updated);
    Node<int,StrengthInTeam>* strength=avlTree_Strength[treeNum].find(updated);
    contestant->Data.m_myStrength=strength;
    update_maxStrengths();
    update_austerity();
}

void mergeContestant(Node<int,ContestantIDInTeam>* mergedArr[],Node<int, ContestantIDInTeam> *arr1[], Node<int, ContestantIDInTeam> *arr2[],int numOfTeam1, int numOfTeam2,int mainTeam,int secTeam,int* totalPlayers,Node<int, ContestantIDInTeam> *multiplePlayersID[])
{
    int team1Index = 0,team2Index = 0,amount=0,countMultiple=0;
    while (team1Index < numOfTeam1 && team2Index < numOfTeam2)
    {
        if(arr1[team1Index]->key<arr2[team2Index]->key)
        {
            mergedArr[amount]=arr1[team1Index];
            team1Index++;
        }
        else if(arr1[team1Index]->key==arr2[team2Index]->key)
        {
            (*totalPlayers)--;
            mergedArr[amount]=arr1[team1Index];
            mergedArr[amount]->Data.m_contestantInAllContestantsTree->Data.deleteTeamId(secTeam);
            mergedArr[amount]->Data.m_contestantInAllContestantsTree->Data.m_numOfTeamsIn--;
            multiplePlayersID[countMultiple]=arr2[team2Index];
            countMultiple++;
            team1Index++;
            team2Index++;
        }
        else
        {
            mergedArr[amount]=arr2[team2Index];
            mergedArr[amount]->Data.m_contestantInAllContestantsTree->Data.changeIdWhenUnited(mainTeam,secTeam);
            team2Index++;
        }
        amount++;
    }
    while (team1Index < numOfTeam1)
    {
        mergedArr[amount]=arr1[team1Index];
        amount++;
        team1Index++;
    }
    while (team2Index < numOfTeam2)
    {
        mergedArr[amount]=arr2[team2Index];
        mergedArr[amount]->Data.m_contestantInAllContestantsTree->Data.changeIdWhenUnited(mainTeam,secTeam);
        amount++;
        team2Index++;
    }
}

void DivideIntoThreeIDGroups(Node<int,ContestantIDInTeam>* arrGroup1[],Node<int,ContestantIDInTeam>* arrGroup2[],Node<int,ContestantIDInTeam>* arrGroup3[],Node<int,ContestantIDInTeam>* mergedArr[],int howMuchInAgroup,int totalPlayers)
{
    for(int i=0;i<totalPlayers;i++)
    {
        if(i<howMuchInAgroup)
        {
            arrGroup1[i]=mergedArr[i];
        }
        else if(i<2*howMuchInAgroup)
        {
            arrGroup2[i%howMuchInAgroup]=mergedArr[i];
        }
        else
        {
            arrGroup3[i%(2*howMuchInAgroup)]=mergedArr[i];
        }
    }
}

void mergeStrength(Node<int,StrengthInTeam>* arr1[],Node<int,StrengthInTeam>* arr2[],Node<int,StrengthInTeam>* mergedArr[], int numOfFirstArr, int numOfSecondArr,Node<int,StrengthInTeam>* multiplePlayersStr[],int* countMultiple)
{
    int team1Index = 0,team2Index = 0,amount=0;
    while (team1Index < numOfFirstArr && team2Index < numOfSecondArr) 
    {
        if(arr2[team2Index]->Data>arr1[team1Index]->Data)
        {
            mergedArr[amount] = arr1[team1Index];
            team1Index++;
        }
        else if(arr1[team1Index]->Data==arr2[team2Index]->Data)
        {
            mergedArr[amount] = arr1[team1Index];
            multiplePlayersStr[(*countMultiple)++]=arr2[team2Index];
            team1Index++;
            team2Index++;
        }
        else
        {
            mergedArr[amount] = arr2[team2Index];
            team2Index++;
        }
        amount++;
    }
    while (team1Index < numOfFirstArr)
    {
        mergedArr[amount] = arr1[team1Index];
        amount++;
        team1Index++;
    }
    while (team2Index < numOfSecondArr)
    {
        mergedArr[amount] = arr2[team2Index];
        amount++;
        team2Index++;
    }
}

void DivideIntoThreeStrGroups(int maxID1,int maxID2,Node<int,StrengthInTeam>* arrGroup1[],Node<int,StrengthInTeam>* arrGroup2[],Node<int,StrengthInTeam>* arrGroup3[],Node<int,StrengthInTeam>* mergedArr[],int totalPlayers)
{
    int currentId=0,group1=0,group2=0,group3=0;
    for(int i=0;i<totalPlayers;i++)
    {
        currentId=mergedArr[i]->Data.m_contestantStrength->Data.m_contestantIDInTeam;
        if(currentId<=maxID1)
        {
            arrGroup1[group1] = mergedArr[i];
            group1++;
        }
        else if(currentId>maxID1&&currentId<=maxID2)
        {
            arrGroup2[group2] = mergedArr[i];
            group2++;
        }
        else
        {
            arrGroup3[group3] = mergedArr[i];
            group3++;
        }
    }
}

Node<int,ContestantIDInTeam>* Team::makeUnitedIDTree(Node<int, ContestantIDInTeam>* arr[], int start, int end)
{
    if (start > end){return nullptr;}
    int mid = (start + end)/2;
    Node<int,ContestantIDInTeam>* root = arr[mid];
    root->Left = makeUnitedIDTree(arr, start, mid-1);
    root->Right = makeUnitedIDTree(arr, mid+1, end);
    return root;
}

Node<int,StrengthInTeam>* Team::makeUnitedStrengthTree(Node<int, StrengthInTeam>* arr[], int start,int end)
{
    if (start > end){return nullptr;}
    int mid = (start + end)/2;
    Node<int,StrengthInTeam>* root = arr[mid];
    root->Left = makeUnitedStrengthTree(arr, start, mid-1);
    root->Right = makeUnitedStrengthTree(arr, mid+1, end);
    return root;
}

void Team::makeUnited(Team &team2)
{
    int numOfPlayersInTeam1=this->m_numOfContestantsInTeam;
    int numOfPlayersInTeam2=team2.m_numOfContestantsInTeam;
    //unite ID and divide to groups
    Node<int,ContestantIDInTeam>* team1Arr[numOfPlayersInTeam1];
    Node<int,ContestantIDInTeam>* team2Arr[numOfPlayersInTeam2];
    Node<int,ContestantIDInTeam>* multiplePlayersID[numOfPlayersInTeam1+numOfPlayersInTeam2];
    putIdInArray(team1Arr);
    team2.putIdInArray(team2Arr);
    int totalPlayers=numOfPlayersInTeam1+numOfPlayersInTeam2;
    Node<int,ContestantIDInTeam>* mergedArr[numOfPlayersInTeam1+numOfPlayersInTeam2];
    mergeContestant(mergedArr,team1Arr,team2Arr,numOfPlayersInTeam1,numOfPlayersInTeam2,m_teamId,team2.m_teamId,&totalPlayers,multiplePlayersID);
    int howMuchInAgroup=ceil((totalPlayers)/3.0);
    int howMuchInAgroup2=howMuchInAgroup;
    if(totalPlayers==1){howMuchInAgroup2=0;}
    int numGroup3=(totalPlayers)-howMuchInAgroup-howMuchInAgroup2;
    Node<int,ContestantIDInTeam>* arrGroup1[howMuchInAgroup];
    Node<int,ContestantIDInTeam>* arrGroup2[howMuchInAgroup];
    Node<int,ContestantIDInTeam>* arrGroup3[numGroup3];
    DivideIntoThreeIDGroups(arrGroup1,arrGroup2,arrGroup3,mergedArr,howMuchInAgroup,totalPlayers);
    
    //unite strength
    Node<int,StrengthInTeam>* team1Sarr[numOfPlayersInTeam1];
    Node<int,StrengthInTeam>* team2Sarr[numOfPlayersInTeam2];
    Node<int,StrengthInTeam>* multiplePlayersStr[numOfPlayersInTeam1+numOfPlayersInTeam2];
    int countMultiple=0;
    putStrengthInArray(team1Sarr,multiplePlayersStr,&countMultiple);
    team2.putStrengthInArray(team2Sarr,multiplePlayersStr,&countMultiple);
    Node<int,StrengthInTeam>* mergedArr1[totalPlayers];
    mergeStrength(team1Sarr,team2Sarr,mergedArr1,numOfPlayersInTeam1,numOfPlayersInTeam2,multiplePlayersStr,&countMultiple);
    //divide strength to groups
    int maxID1=arrGroup1[howMuchInAgroup-1]->key;
    int maxID2=0;
    if(howMuchInAgroup2!=0){maxID2=arrGroup2[howMuchInAgroup-1]->key;}
    Node<int,StrengthInTeam>* arrG1[howMuchInAgroup];
    Node<int,StrengthInTeam>* arrG2[howMuchInAgroup];
    Node<int,StrengthInTeam>* arrG3[numGroup3];
    DivideIntoThreeStrGroups(maxID1,maxID2,arrG1,arrG2,arrG3,mergedArr1,totalPlayers);
    
    //DELETE MULTIPLE PLAYERS ID AND STR
    for(int i=0;i<(numOfPlayersInTeam1+numOfPlayersInTeam2)-totalPlayers;i++)
    {
        delete multiplePlayersID[i];
        delete multiplePlayersStr[i];
    }
    //build new uniting group :) 
    avlTree_Strength[0].root= makeUnitedStrengthTree(arrG1,0,howMuchInAgroup-1);
    if(avlTree_Strength[0].root!= nullptr) {
        avlTree_Strength[0].root->Parent = nullptr;
    }
    avlTree_Strength[0].PostOrderUpdateValue(avlTree_Strength[0].root);
    avlTree_ID[0].root= makeUnitedIDTree(arrGroup1,0,howMuchInAgroup-1);
    if(avlTree_ID[0].root!= nullptr) {
        avlTree_ID[0].root->Parent = nullptr;
    }
    avlTree_ID[0].PostOrderUpdateValue(avlTree_ID[0].root);
    avlTree_Strength[1].root= makeUnitedStrengthTree(arrG2,0,howMuchInAgroup2-1);
    if(avlTree_Strength[1].root!= nullptr) {
        avlTree_Strength[1].root->Parent = nullptr;
    }
    avlTree_Strength[1].PostOrderUpdateValue(avlTree_Strength[1].root);
    avlTree_ID[1].root= makeUnitedIDTree(arrGroup2,0,howMuchInAgroup2-1);
    if(avlTree_ID[1].root!= nullptr) {
        avlTree_ID[1].root->Parent = nullptr;
    }
    avlTree_ID[1].PostOrderUpdateValue(avlTree_ID[1].root);
    avlTree_Strength[2].root= makeUnitedStrengthTree(arrG3,0,numGroup3-1);
    if(avlTree_Strength[2].root!= nullptr) {
        avlTree_Strength[2].root->Parent = nullptr;
    }
    avlTree_Strength[2].PostOrderUpdateValue(avlTree_Strength[2].root);
    avlTree_ID[2].root= makeUnitedIDTree(arrGroup3,0,numGroup3-1);
    if(avlTree_ID[2].root!= nullptr) {
        avlTree_ID[2].root->Parent = nullptr;
    }
    avlTree_ID[2].PostOrderUpdateValue(avlTree_ID[2].root);
    m_numOfPlayersInGroup[0]=howMuchInAgroup;
    m_numOfPlayersInGroup[1]=howMuchInAgroup2;
    m_numOfPlayersInGroup[2]=numGroup3;
    m_numOfContestantsInTeam=totalPlayers;
}

void Team::putIdInArray(Node<int,ContestantIDInTeam>** teamArr)
{
    int index=0;
    for(int i=0;i<3;i++)
    {
        this->avlTree_ID[i].InOrder(avlTree_ID[i].root,teamArr,index);
    }
}

void Team::putStrengthInArray(Node<int, StrengthInTeam>** teamArr,Node<int, StrengthInTeam>** multiplePlayersStr,int* countMultiple)
{
    int index=0;
    Node<int,StrengthInTeam>* mergeStrengthTwoTrees[m_numOfPlayersInGroup[0]+m_numOfPlayersInGroup[1]];
    int maxNumInGroup=this->max(m_numOfPlayersInGroup[0],m_numOfPlayersInGroup[1],m_numOfPlayersInGroup[2]);
    Node<int,StrengthInTeam>* groupOnTree[3][maxNumInGroup];
    for(int i=0;i<3;i++)
    {
        avlTree_Strength[i].InOrder(avlTree_Strength[i].root,groupOnTree[i],index);
        index=0;
    }
    mergeStrength(groupOnTree[0],groupOnTree[1],mergeStrengthTwoTrees,m_numOfPlayersInGroup[0],m_numOfPlayersInGroup[1],multiplePlayersStr,countMultiple);
    mergeStrength(mergeStrengthTwoTrees,groupOnTree[2],teamArr,(m_numOfPlayersInGroup[0]+m_numOfPlayersInGroup[1]),m_numOfPlayersInGroup[2],multiplePlayersStr,countMultiple);
}

int Team::caseTwoRightOneMiddle()
{
    Node<int,StrengthInTeam>* BestIn1=avlTree_ID[0].findLargest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* BestIn2=avlTree_ID[1].findLargest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* secondBestIn2=avlTree_ID[1].findSecondLargest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=avlTree_Strength[0].findLargest()->key;
    (max1-BestIn1->key)!=0?max1=max1:max1=avlTree_Strength[0].findSecondLargest()->key;
    max2=avlTree_Strength[1].findLargest()->key;
    int secondMax2=avlTree_Strength[1].findSecondLargest()->key;
    if((BestIn2->key==secondMax2&&secondBestIn2->key==max2)||(BestIn2->key==max2&&secondBestIn2->key==secondMax2))
    {
        max2=avlTree_Strength[1].findThirdLargest()->key;
    }
    if(BestIn2->key==max2||secondBestIn2->key==max2)
    {
        max2=avlTree_Strength[1].findSecondLargest()->key;
    }
    max2=std::max(max2,BestIn1->key);
    max3=std::max(avlTree_Strength[2].findLargest()->key,secondBestIn2->key);
    return (max1+max2+max3);
}

int Team::caseTwoLeftOneMiddle() {
    Node<int,StrengthInTeam>* SmallestIn2=avlTree_ID[1].findSmallest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* secondSmallestIn2=avlTree_ID[1].findSecondSmallest()->Data.m_myStrength;
    Node<int,StrengthInTeam>* SmallestIn3=avlTree_ID[2].findSmallest()->Data.m_myStrength;
    int max1,max2,max3;
    max1=std::max(avlTree_Strength[0].findLargest()->key,secondSmallestIn2->key);
    max2=avlTree_Strength[1].findLargest()->key;
    int secondMax2=avlTree_Strength[1].findSecondLargest()->key;
    if((SmallestIn2->key==secondMax2&&secondSmallestIn2->key==max2)||(SmallestIn2->key==max2&&secondSmallestIn2->key==secondMax2))
    {
        max2=avlTree_Strength[1].findThirdLargest()->key;
    }
    if(SmallestIn2->key==max2||secondSmallestIn2->key==max2)
    {
        max2=avlTree_Strength[1].findSecondLargest()->key;
    }
    max2=std::max(max2,SmallestIn3->key);
    max3=avlTree_Strength[2].findLargest()->key;
    (max3-SmallestIn3->key)!=0?max3=max3:max3=avlTree_Strength[2].findSecondLargest()->key;
    return (max1+max2+max3);
}
