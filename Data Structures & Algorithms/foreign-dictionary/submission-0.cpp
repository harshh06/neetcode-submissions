class Solution {
public:
    string foreignDictionary(vector<string>& words) {
        unordered_map<char, vector<char>> mp;
        vector<int> indegree(26, 0);
        unordered_set<char> chrs;
        string res = "";
        for (const auto& word : words) {
            for (char ch : word) {
                chrs.insert(ch);
            }
        }
        for(int i = 0; i < words.size()-1; i++) {
            string word1 = words[i];
            string word2 = words[i+1];
            int n = word1.size();
            int m = word2.size();
            int j=0, k=0;
            while(j<n || k<m) {
                if(j<n && k>=m) return "";
                if(j>=n && k<m) break;
                if(word1[j] == word2[k]) {
                    j++;
                    k++;
                } else {
                    mp[word1[j]].push_back(word2[k]);
                    indegree[words[i+1][k] - 'a'] +=1 ;
                    break;
                }
            }
        }
        queue<char> q;
        for(char ch: chrs) {
            if(indegree[ch - 'a'] == 0) {
                q.push(ch);
            }
        }
        while(!q.empty()) {
            char curChar = q.front();
            q.pop();
            res += curChar;
            auto it = mp.find(curChar);
            if(it != mp.end()) {
                for(char ch: it->second) {
                    if(--indegree[ch - 'a'] == 0) q.push(ch);
                }
            }
        }
        return res.size() == chrs.size() ? res : "";
    }
};
